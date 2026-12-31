/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   characters.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: emunoz <emunoz@student.42urduliz.com>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/04/05 11:37:59 by ngastana          #+#    #+#             */
/*   Updated: 2026/12/30 15:00:00 by emunoz           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

bool	is_space(char character)
{
	return (character == ' ' || (character >= '\t' && character <= '\r'));
}

bool	is_quote(char character)
{
	return (character == '\'' || character == '"');
}

/* Says if a word ends here. */
bool	is_separator(const char *input)
{
	return (is_space(*input) || *input == '<' || *input == '>'
		|| *input == '|' || *input == '(' || *input == ')' || *input == ';'
		|| ft_strncmp(input, "&&", 2) == 0);
}
