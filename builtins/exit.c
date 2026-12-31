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
#include <limits.h>
#include <stdlib.h>
#include <unistd.h>

/* It counts downwards, because the lowest number has no positive one. */
static bool	read_number(const char *text, long long *number)
{
	const bool	is_negative = *text == '-';
	int			digit;

	if (*text == '-' || *text == '+')
		text++;
	if (!*text)
		return (false);
	*number = 0;
	while (ft_isdigit(*text))
	{
		digit = *text - '0';
		if (*number < (LLONG_MIN + digit) / 10)
			return (false);
		*number = *number * 10 - digit;
		text++;
	}
	if (*text || (!is_negative && *number == LLONG_MIN))
		return (false);
	if (!is_negative)
		*number = -*number;
	return (true);
}

/* It does not end the program: main does, after freeing everything. */
int	run_exit(t_shell *shell, char **arguments)
{
	long long	number;

	if (isatty(STDIN_FILENO))
		ft_putstr_fd("exit\n", STDERR_FILENO);
	shell->is_exiting = true;
	if (!arguments[1])
		return (g_exit_status);
	if (!read_number(arguments[1], &number))
		return (print_error("exit", "numeric argument required",
				SYNTAX_ERROR));
	if (arguments[2])
	{
		shell->is_exiting = false;
		return (print_error("exit", "too many arguments", EXIT_FAILURE));
	}
	return ((unsigned char)number);
}
