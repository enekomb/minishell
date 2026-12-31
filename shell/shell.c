/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   shell.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ngastana <ngastana@student.42urduliz.c     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/03/26 16:21:13 by ngastana          #+#    #+#             */
/*   Updated: 2026/12/30 15:00:00 by ngastana         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"
#include <stdlib.h>

/* SHLVL counts how many shells are open one inside another. */
static void	increase_shell_level(t_shell *shell)
{
	const char	*old_level = get_value("SHLVL", shell->environment);
	int			level;
	char		*variable;

	level = 1;
	if (old_level)
		level = ft_atoi(old_level) + 1;
	variable = join_and_free(ft_strdup("SHLVL="), ft_itoa(level));
	if (variable)
		set_and_export(shell, variable);
	free(variable);
}

bool	start_shell(t_shell *shell, char **environment)
{
	*shell = (t_shell){0};
	shell->environment = copy_variables(environment);
	shell->exported = copy_variables(environment);
	if (!shell->environment || !shell->exported)
	{
		free_shell(shell);
		return (false);
	}
	increase_shell_level(shell);
	return (true);
}

void	free_shell(t_shell *shell)
{
	free_tokens(&shell->tokens);
	free_list(shell->environment);
	free_list(shell->exported);
}
