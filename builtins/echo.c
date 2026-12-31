/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   echo.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: emunoz <emunoz@student.42urduliz.com>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/04/23 19:05:49 by ngastana          #+#    #+#             */
/*   Updated: 2026/12/30 15:00:00 by emunoz           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"
#include <stdio.h>
#include <stdlib.h>

/* -n, and also -nnn: no line break at the end. */
static bool	is_no_newline_option(const char *argument)
{
	if (!argument || argument[0] != '-' || argument[1] != 'n')
		return (false);
	argument++;
	while (*argument == 'n')
		argument++;
	return (*argument == '\0');
}

int	run_echo(t_shell *shell, char **arguments)
{
	int		index;
	bool	has_newline;

	(void)shell;
	index = 1;
	while (is_no_newline_option(arguments[index]))
		index++;
	has_newline = index == 1;
	while (arguments[index])
	{
		printf("%s", arguments[index]);
		index++;
		if (arguments[index])
			printf(" ");
	}
	if (has_newline)
		printf("\n");
	return (EXIT_SUCCESS);
}
