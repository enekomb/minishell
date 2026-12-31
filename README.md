# Minishell

**A terminal made from scratch, with its pipes and its quirks.**

42 Urduliz · July 2024 · In a group, with [Nerea Gastanaga](https://www.linkedin.com/in/nereagastanagaartetxe/) · C, processes, signals

![Minishell running commands with pipes and redirections](.github/cover.webp)

## The brief

Write a shell that behaves like bash. It sounds like little until you stop to think about what happens when you press Enter.

## What happens with `cat < notes.txt | grep "hello $USER"`

1. **Split.** Separate words, `|` and `<`, without breaking what is inside quotes.
2. **Check.** Make sure no command is missing after a pipe and no file after an arrow.
3. **Replace.** Swap `$USER` for its value. Inside double quotes, yes; inside single ones, no.
4. **Launch.** One process per command, all at once, with the output of each plugged into the input of the next.
5. **Wait.** Collect them all and remember how the last one ended, which is what `echo $?` shows.

## The hard part

`cd`, `export` and `exit` cannot be separate programs: a child process cannot change its parent's folder. They have to run inside
the shell itself. And Ctrl+C must stop the running program, not the shell, and behave differently if you are typing a heredoc.

## What has been fixed since

Compared with bash on more than 90 commands, bugs came up: `grep "a b"` split the text in two and `yes | head` hung, because
processes ran one at a time. Those parts are rewritten. Today it only differs in what the brief does not ask for, such as `;`.

## Try it

```bash
git clone https://github.com/enekomb/minishell.git
cd minishell
make
./minishell
```

On a Mac, the third line is `make READLINE=$(brew --prefix readline)`.

| System | What you need |
|---|---|
| Linux | `sudo apt install build-essential git libreadline-dev` on Debian or Ubuntu |
| macOS | [Homebrew](https://brew.sh), and `brew install readline` |
| Windows | [WSL](https://learn.microsoft.com/windows/wsl/install), and then the same as on Linux |

Some ideas once you are inside:

```bash
ls -l | grep make | wc -l
echo "I am $USER" and '$USER' > who.txt
cat << end >> who.txt
export CITY=Bilbao
echo $CITY $?
```

`make test` runs 110 sessions in minishell and in bash, and compares them. It needs Python 3.

## The code

A line goes through these folders in this order:

```
main.c         Reads lines until "exit" or Ctrl+D
minishell.h    Types and functions shared by all the files
shell/         Start and end, signals at the prompt, errors
lexer/         Splits the line into words, pipes and redirections
parser/        Syntax, heredocs, quotes and $VARIABLES
executor/      Pipes, redirections, processes and PATH
builtins/      cd, echo, env, exit, export, pwd and unset
environment/   The list of variables
libft/         Our C library
test/          Sessions compared with bash, and keys in a real terminal
```

---

After handing it in I have gone over it with the help of AI (Claude Code). If you are at 42, read it to
understand it, but write your own: that is what the project is for.

[MIT](LICENSE) · Eneko Muñoz Bordona, with Nerea Gastanaga
