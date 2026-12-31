/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   expand_variables.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: emunoz <emunoz@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/02/21 12:00:00 by emunoz            #+#    #+#             */
/*   Updated: 2026/12/30 15:00:00 by emunoz           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"
#include <stdlib.h>

static size_t	measure_name(const char *text)
{
	size_t	length;

	length = 0;
	if (ft_isdigit(text[0]))
		return (0);
	while (ft_isalnum(text[length]) || text[length] == '_')
		length++;
	return (length);
}

/* A variable that does not exist is an empty text. */
static char	*copy_value(const char *name, size_t length, char **environment)
{
	char		*exact_name;
	const char	*value;

	exact_name = ft_substr(name, 0, length);
	if (!exact_name)
		return (NULL);
	value = get_value(exact_name, environment);
	free(exact_name);
	if (!value)
		value = "";
	return (ft_strdup(value));
}

/* A piece is $?, a $VARIABLE or the text up to the next dollar sign. */
static char	*read_piece(const char *text, size_t *position, char **environment)
{
	const size_t	start = *position;
	size_t			name_length;

	if (text[start] == '$' && text[start + 1] == '?')
	{
		*position += 2;
		return (ft_itoa(g_exit_status));
	}
	name_length = 0;
	if (text[start] == '$')
		name_length = measure_name(text + start + 1);
	if (name_length > 0)
	{
		*position += name_length + 1;
		return (copy_value(text + start + 1, name_length, environment));
	}
	(*position)++;
	while (text[*position] && text[*position] != '$')
		(*position)++;
	return (ft_substr(text, start, *position - start));
}

char	*expand_variables(const char *text, char **environment)
{
	char	*result;
	size_t	position;

	result = ft_strdup("");
	position = 0;
	while (result && text[position])
		result = join_and_free(result,
				read_piece(text, &position, environment));
	return (result);
}
