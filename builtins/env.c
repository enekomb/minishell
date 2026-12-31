/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   env.c                                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: emunoz <emunoz@student.42urduliz.com>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/04/16 15:34:57 by ngastana          #+#    #+#             */
/*   Updated: 2026/12/30 15:00:00 by emunoz           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"
#include <stdio.h>
#include <stdlib.h>

int	run_env(t_shell *shell, char **arguments)
{
	int	index;

	if (arguments[1])
		return (print_error("env", "arguments are not supported",
				EXIT_FAILURE));
	index = 0;
	while (shell->environment[index])
	{
		if (ft_strchr(shell->environment[index], '='))
			printf("%s\n", shell->environment[index]);
		index++;
	}
	return (EXIT_SUCCESS);
}
