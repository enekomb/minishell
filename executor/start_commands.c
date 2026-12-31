/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   start_commands.c                                   :+:      :+:    :+:   */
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
#include <unistd.h>

#define READ_END 0
#define WRITE_END 1

/* Puts one of the ends of a pipe in the place of the input or the output. */
static void	move_descriptor(int source, int target)
{
	if (source == target)
		return ;
	dup2(source, target);
	close(source);
}

/* Never returns: it is the whole life of the new process. */
static void	run_in_new_process(t_shell *shell, const t_token *command,
	int input, const int next_pipe[2])
{
	char	**arguments;

	restore_signals();
	move_descriptor(input, STDIN_FILENO);
	if (next_pipe[READ_END] != STDIN_FILENO)
		close(next_pipe[READ_END]);
	move_descriptor(next_pipe[WRITE_END], STDOUT_FILENO);
	if (!apply_redirections(command))
		exit(EXIT_FAILURE);
	arguments = collect_arguments(command);
	if (!arguments || !arguments[0])
		exit(EXIT_SUCCESS);
	run_command(shell, arguments);
}

/* The last command has no next pipe: it writes to the normal output. */
static bool	open_next_pipe(t_token *command, int next_pipe[2])
{
	next_pipe[READ_END] = STDIN_FILENO;
	next_pipe[WRITE_END] = STDOUT_FILENO;
	if (!find_next_command(command) || pipe(next_pipe) == 0)
		return (true);
	perror("minishell: pipe");
	return (false);
}

static void	close_used_descriptors(int input, int output)
{
	if (input != STDIN_FILENO)
		close(input);
	if (output != STDOUT_FILENO)
		close(output);
}

/*
** All the commands run at once, each one connected to the next: that is why
** "yes | head" ends when head has enough. Returns the last process.
*/
pid_t	start_commands(t_shell *shell)
{
	t_token	*command;
	int		next_pipe[2];
	int		input;
	pid_t	process;

	process = -1;
	input = STDIN_FILENO;
	command = shell->tokens;
	while (command && open_next_pipe(command, next_pipe))
	{
		process = fork();
		if (process == 0)
			run_in_new_process(shell, command, input, next_pipe);
		if (process < 0)
			perror("minishell: fork");
		close_used_descriptors(input, next_pipe[WRITE_END]);
		input = next_pipe[READ_END];
		command = find_next_command(command);
	}
	return (process);
}
