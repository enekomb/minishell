/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   exit.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ngastana <ngastana@student.42urduliz.c     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/04/04 12:59:42 by ngastana          #+#    #+#             */
/*   Updated: 2026/12/30 15:00:00 by ngastana         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"
#include <unistd.h>
#include <stdlib.h>

#define MAX_DIGITS 18

static bool	is_number(const char *text)
{
	if (*text == '-' || *text == '+')
		text++;
	if (!*text || ft_strlen(text) > MAX_DIGITS)
		return (false);
	while (ft_isdigit(*text))
		text++;
	return (*text == '\0');
}

/* It does not end the program: main does, after freeing everything. */
int	run_exit(t_shell *shell, char **arguments)
{
	if (isatty(STDIN_FILENO))
		ft_putstr_fd("exit\n", STDERR_FILENO);
	shell->is_exiting = true;
	if (!arguments[1])
		return (g_exit_status);
	if (!is_number(arguments[1]))
		return (print_error("exit", "numeric argument required",
				SYNTAX_ERROR));
	if (arguments[2])
	{
		shell->is_exiting = false;
		return (print_error("exit", "too many arguments", EXIT_FAILURE));
	}
	return ((unsigned char)ft_atoi(arguments[1]));
}
