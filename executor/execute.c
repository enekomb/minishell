/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   execute.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ngastana <ngastana@student.42urduliz.c     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/04/04 12:59:42 by ngastana          #+#    #+#             */
/*   Updated: 2026/12/30 15:00:00 by ngastana         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"
#include <stdio.h>
#include <stdlib.h>
#include <sys/wait.h>
#include <unistd.h>

/* A command stopped by a signal ends with 128 plus the number of the signal. */
static int	read_exit_status(int status)
{
	if (!WIFSIGNALED(status))
		return (WEXITSTATUS(status));
	if (WTERMSIG(status) == SIGQUIT)
		ft_putstr_fd("Quit", STDOUT_FILENO);
	if (WTERMSIG(status) != SIGPIPE)
		ft_putstr_fd("\n", STDOUT_FILENO);
	return (128 + WTERMSIG(status));
}

/* The status of a pipeline is that of its last command. */
static void	wait_for_commands(pid_t last_process)
{
	int		status;
	pid_t	process;

	g_exit_status = EXIT_FAILURE;
	process = wait(&status);
	while (process > 0)
	{
		if (process == last_process)
			g_exit_status = read_exit_status(status);
		process = wait(&status);
	}
}

/* cd, export or exit have to change this process: they run without a fork. */
static void	run_in_this_process(t_shell *shell, char **arguments)
{
	const int	saved_input = dup(STDIN_FILENO);
	const int	saved_output = dup(STDOUT_FILENO);

	if (!apply_redirections(shell->tokens))
		g_exit_status = EXIT_FAILURE;
	else if (arguments[0])
		g_exit_status = find_builtin(arguments[0])(shell, arguments);
	else
		g_exit_status = EXIT_SUCCESS;
	fflush(stdout);
	dup2(saved_input, STDIN_FILENO);
	dup2(saved_output, STDOUT_FILENO);
	close(saved_input);
	close(saved_output);
}

void	execute(t_shell *shell)
{
	char	**arguments;

	arguments = collect_arguments(shell->tokens);
	if (!arguments)
		return ;
	if (!find_next_command(shell->tokens)
		&& (!arguments[0] || find_builtin(arguments[0])))
		run_in_this_process(shell, arguments);
	else
	{
		ignore_signals();
		wait_for_commands(start_commands(shell));
	}
	free_list(arguments);
}
