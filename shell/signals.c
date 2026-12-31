/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   signals.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: emunoz <emunoz@student.42urduliz.com>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/04/03 16:17:13 by ngastana          #+#    #+#             */
/*   Updated: 2026/12/30 15:00:00 by emunoz           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"
#include <signal.h>
#include <stdio.h>
#include <unistd.h>
#include <readline/readline.h>

/* Ctrl+C at the prompt: throws away what was being typed. */
static void	show_new_prompt(int signal_number)
{
	(void)signal_number;
	g_exit_status = INTERRUPTED;
	ft_putstr_fd("\n", STDOUT_FILENO);
	rl_replace_line("", 0);
	rl_on_new_line();
	rl_redisplay();
}

/* Closing the input makes readline return: the heredoc is abandoned. */
static void	abandon_heredoc(int signal_number)
{
	(void)signal_number;
	g_exit_status = INTERRUPTED;
	ft_putstr_fd("\n", STDOUT_FILENO);
	close(STDIN_FILENO);
}

void	listen_to_signals_at_prompt(void)
{
	signal(SIGINT, show_new_prompt);
	signal(SIGQUIT, SIG_IGN);
}

void	listen_to_signals_in_heredoc(void)
{
	signal(SIGINT, abandon_heredoc);
	signal(SIGQUIT, SIG_IGN);
}
