/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   unset.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ngastana <ngastana@student.42urduliz.c     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/05/05 15:58:57 by ngastana          #+#    #+#             */
/*   Updated: 2026/12/30 15:00:00 by ngastana         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"
#include <stdlib.h>

int	run_unset(t_shell *shell, char **arguments)
{
	int	index;

	index = 1;
	while (arguments[index])
	{
		if (!ft_strchr(arguments[index], '='))
		{
			remove_variable(arguments[index], shell->environment);
			remove_variable(arguments[index], shell->exported);
		}
		index++;
	}
	return (EXIT_SUCCESS);
}
