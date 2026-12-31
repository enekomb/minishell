/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   read_variables.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ngastana <ngastana@student.42urduliz.c     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/05/01 19:06:56 by ngastana          #+#    #+#             */
/*   Updated: 2026/12/30 15:00:00 by ngastana         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

/* The name is what goes before the equals sign, or everything. */
size_t	get_name_length(const char *variable)
{
	size_t	length;

	length = 0;
	while (variable[length] && variable[length] != '=')
		length++;
	return (length);
}

/* The name may also be a whole NAME=value. Returns -1 if it does not exist. */
int	find_variable(const char *name, char **variables)
{
	const size_t	length = get_name_length(name);
	int				index;

	index = 0;
	while (variables[index])
	{
		if (get_name_length(variables[index]) == length
			&& ft_strncmp(variables[index], name, length) == 0)
			return (index);
		index++;
	}
	return (-1);
}

/* Returns NULL if it does not exist or has no value. */
char	*get_value(const char *name, char **variables)
{
	const int	index = find_variable(name, variables);
	char		*equals_sign;

	if (index < 0)
		return (NULL);
	equals_sign = ft_strchr(variables[index], '=');
	if (!equals_sign)
		return (NULL);
	return (equals_sign + 1);
}
