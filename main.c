/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ngastana <ngastana@student.42urduliz.c     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/03/26 16:21:13 by ngastana          #+#    #+#             */
/*   Updated: 2026/12/30 15:00:00 by ngastana         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <readline/history.h>
#include <readline/readline.h>

/* \001 and \002 tell readline that the colours take up no space. */
#define COLOR "\001\033[1m\002\001\033[38;5;226m\002"
#define NO_COLOR "\001\033[0m\002"
#define PROMPT "Minishell-3.2$ "

int	g_exit_status = EXIT_SUCCESS;

static void	run_line(t_shell *shell, const char *line)
{
	shell->tokens = read_tokens(line);
	if (shell->tokens && parse(shell) && shell->tokens)
		execute(shell);
	free_tokens(&shell->tokens);
}

/* readline returns NULL with Ctrl+D or when the input ends. */
static void	read_lines(t_shell *shell)
{
	char	*line;

	while (!shell->is_exiting)
	{
		listen_to_signals_at_prompt();
		line = readline(COLOR PROMPT NO_COLOR);
		if (!line)
		{
			ft_putstr_fd("exit\n", STDOUT_FILENO);
			return ;
		}
		if (*line)
			add_history(line);
		run_line(shell, line);
		free(line);
	}
}

int	main(int argc, char **argv, char **environment)
{
	t_shell	shell;

	(void)argc;
	(void)argv;
	if (!start_shell(&shell, environment))
	{
		perror("minishell");
		return (EXIT_FAILURE);
	}
	read_lines(&shell);
	rl_clear_history();
	free_shell(&shell);
	return (g_exit_status);
}
