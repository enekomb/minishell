/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   export.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ngastana <ngastana@student.42urduliz.c     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/05/01 16:09:42 by ngastana          #+#    #+#             */
/*   Updated: 2026/12/30 15:00:00 by ngastana         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"
#include <stdio.h>
#include <stdlib.h>

/* Letters, numbers and _, but the first one cannot be a number. */
static bool	is_valid_name(const char *variable)
{
	const size_t	length = get_name_length(variable);
	size_t			index;

	if (length == 0 || ft_isdigit(variable[0]))
		return (false);
	index = 0;
	while (index < length)
	{
		if (!ft_isalnum(variable[index]) && variable[index] != '_')
			return (false);
		index++;
	}
	return (true);
}

static void	print_variable(const char *variable)
{
	const int	name_length = get_name_length(variable);

	if (variable[name_length] == '=')
		printf("declare -x %.*s=\"%s\"\n", name_length, variable,
			variable + name_length + 1);
	else
		printf("declare -x %s\n", variable);
}

/* After a swap it goes back one place, in case it has to go up further. */
static void	sort_variables(char **variables)
{
	char	*first;
	int		index;

	index = 0;
	while (variables[index] && variables[index + 1])
	{
		first = variables[index];
		if (ft_strncmp(first, variables[index + 1], ft_strlen(first) + 1) > 0)
		{
			variables[index] = variables[index + 1];
			variables[index + 1] = first;
			if (index > 0)
				index--;
		}
		else
			index++;
	}
}

/* Without a value, the variable is only shown in the list of "export". */
static int	export_variable(t_shell *shell, const char *variable)
{
	if (!is_valid_name(variable))
		return (print_error(variable, "not a valid identifier", EXIT_FAILURE));
	if (ft_strchr(variable, '='))
		set_and_export(shell, variable);
	else if (find_variable(variable, shell->exported) < 0)
		set_variable(variable, &shell->exported);
	return (EXIT_SUCCESS);
}

int	run_export(t_shell *shell, char **arguments)
{
	int	index;
	int	status;

	index = 0;
	if (!arguments[1])
	{
		sort_variables(shell->exported);
		while (shell->exported[index])
			print_variable(shell->exported[index++]);
		return (EXIT_SUCCESS);
	}
	status = EXIT_SUCCESS;
	while (arguments[++index])
	{
		if (export_variable(shell, arguments[index]) != EXIT_SUCCESS)
			status = EXIT_FAILURE;
	}
	return (status);
}
