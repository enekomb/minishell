"""Runs the same commands in minishell and in bash, and compares what they do.

Usage: make test

Each line of commands.txt is a session, where a backslash and an n separate what is typed. The output and the
exit status have to be the same. The text of the errors can be different, but both or none have to complain.
"""

import os
import pathlib
import pty
import re
import select
import subprocess
import sys
import tempfile
import time

TEST_FOLDER = pathlib.Path(__file__).parent
MINISHELL = str(TEST_FOLDER.parent.resolve() / "minishell")
ENVIRONMENT = {"PATH": "/usr/bin:/bin", "HOME": "/root", "LC_ALL": "C", "TERM": "xterm"}
PROMPT_AND_TYPED_LINE = re.compile(r"(?:\x1b\[[0-9;]*m)*(?:Minishell-3\.2\$|>) (?:\x1b\[[0-9;]*m)*[^\n]*\n?")
# These are not part of the project: minishell explains it and bash runs them.
NOT_SUPPORTED = ("echo $? ; true", "ls ||", "ls && pwd", "(ls)", "ls ;", 'echo "not closed')
CTRL_C = b"\x03"
CTRL_D = b"\x04"
CTRL_BACKSLASH = b"\x1c"


def create_files():
    pathlib.Path("letters").write_text("a b\nab\nz a b\n")
    pathlib.Path("not_executable").write_text("x")
    script = pathlib.Path("script.sh")
    script.write_text('#!/bin/sh\necho "argument $1"\nexit 7\n')
    script.chmod(0o755)


def run(shell, commands):
    for path in pathlib.Path(".").glob("output*"):
        path.unlink()
    environment = {**ENVIRONMENT, "PWD": os.getcwd()}
    result = subprocess.run(
        shell, input=commands, capture_output=True, text=True, timeout=10, env=environment
    )
    output = (
        re.sub(r"exit\n$", "", PROMPT_AND_TYPED_LINE.sub("", result.stdout))
        if shell == [MINISHELL]
        else result.stdout
    )
    return output, result.returncode, bool(result.stderr)


def compare_with_bash():
    """Returns how many sessions are different."""
    sessions = (TEST_FOLDER / "commands.txt").read_text().splitlines()
    differences = 0
    for session in sessions:
        commands = session.replace("\\n", "\n") + "\n"
        ours = run([MINISHELL], commands)
        if session in NOT_SUPPORTED:
            expected = ("", 2, True)
        else:
            expected = run(["bash", "--norc"], commands)
        if ours != expected:
            differences += 1
            print(f"DIFFERENT: {session}\n  expected:  {expected}\n  minishell: {ours}")
    print(f"{len(sessions)} sessions, {differences} different")
    return differences


class Terminal:
    """A minishell in a real terminal, to try the keys that send signals."""

    def __init__(self):
        self.process, self.terminal = pty.fork()
        if self.process == 0:
            os.execve(MINISHELL, [MINISHELL], ENVIRONMENT)
        self.read()

    def read(self):
        output = b""
        while select.select([self.terminal], [], [], 0.4)[0]:
            try:
                output += os.read(self.terminal, 4096)
            except OSError:
                break
        return output.decode(errors="replace")

    def press(self, keys):
        os.write(self.terminal, keys)
        return self.read()

    def get_status(self):
        lines = self.press(b"echo $?\r").splitlines()
        return next((line for line in lines if line.isdigit()), None)


def check(name, is_correct):
    print(f"{'OK' if is_correct else 'WRONG'}: {name}")
    return 0 if is_correct else 1


def check_signals():
    """Returns how many checks fail."""
    terminal = Terminal()
    failures = check(
        "Ctrl+C at the prompt gives a new one", "Minishell" in terminal.press(b"half a line" + CTRL_C)
    )
    failures += check("and leaves the status 130", terminal.get_status() == "130")
    terminal.press(b"sleep 30\r")
    start = time.monotonic()
    terminal.press(CTRL_C)
    failures += check(
        "Ctrl+C stops a command", terminal.get_status() == "130" and time.monotonic() - start < 5
    )
    terminal.press(b"cat << END\r")
    terminal.press(b"line\r")
    failures += check("Ctrl+C abandons a heredoc", "Minishell" in terminal.press(CTRL_C))
    failures += check("and leaves the status 130", terminal.get_status() == "130")
    terminal.press(b"cat\r")
    failures += check("Ctrl+\\ stops a command", "Quit" in terminal.press(CTRL_BACKSLASH))
    failures += check("and leaves the status 131", terminal.get_status() == "131")
    failures += check("Ctrl+D leaves", "exit" in terminal.press(CTRL_D))
    os.waitpid(terminal.process, 0)
    return failures


if __name__ == "__main__":
    with tempfile.TemporaryDirectory() as folder:
        os.chdir(folder)
        create_files()
        total_failures = compare_with_bash() + check_signals()
        os.chdir("/")
    sys.exit(1 if total_failures else 0)
