/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   change_variables.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ngastana <ngastana@student.42urduliz.c     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/05/01 19:06:56 by ngastana          #+#    #+#             */
/*   Updated: 2026/12/30 15:00:00 by ngastana         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"
#include <stdlib.h>

static int	count_variables(char **variables)
{
	int	count;

	count = 0;
	while (variables[count])
		count++;
	return (count);
}

/* The copy has room for one more variable. */
char	**copy_variables(char **variables)
{
	char	**copy;
	int		index;

	copy = ft_calloc(count_variables(variables) + 2, sizeof(char *));
	index = 0;
	while (copy && variables[index])
	{
		copy[index] = ft_strdup(variables[index]);
		index++;
	}
	return (copy);
}

/* Replaces the variable, or adds it at the end if it is new. */
void	set_variable(const char *variable, char ***variables)
{
	const int	index = find_variable(variable, *variables);
	char		**longer_list;

	if (index >= 0)
	{
		free((*variables)[index]);
		(*variables)[index] = ft_strdup(variable);
		return ;
	}
	longer_list = copy_variables(*variables);
	if (!longer_list)
		return ;
	longer_list[count_variables(longer_list)] = ft_strdup(variable);
	free_list(*variables);
	*variables = longer_list;
}

void	remove_variable(const char *name, char **variables)
{
	int	index;

	index = find_variable(name, variables);
	if (index < 0)
		return ;
	free(variables[index]);
	while (variables[index])
	{
		variables[index] = variables[index + 1];
		index++;
	}
}

void	set_and_export(t_shell *shell, const char *variable)
{
	set_variable(variable, &shell->environment);
	set_variable(variable, &shell->exported);
}
