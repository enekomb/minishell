/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   read_tokens.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ngastana <ngastana@student.42urduliz.c     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/04/05 09:25:21 by ngastana          #+#    #+#             */
/*   Updated: 2026/12/30 15:00:00 by ngastana         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"
#include <unistd.h>

/* A word goes on until a separator out of quotes. -1: a quote is not closed. */
static int	measure_word(const char *input)
{
	int			length;
	const char	*closing_quote;

	length = 0;
	while (input[length] && !is_separator(input + length))
	{
		if (is_quote(input[length]))
		{
			closing_quote = ft_strchr(input + length + 1, input[length]);
			if (!closing_quote)
				return (-1);
			length = closing_quote - input;
		}
		length++;
	}
	return (length);
}

static bool	read_word(const char **input, t_token **tokens)
{
	const int	length = measure_word(*input);
	char		*word;

	if (length < 0)
	{
		g_exit_status = SYNTAX_ERROR;
		ft_putstr_fd("minishell: close the quotation marks\n", STDERR_FILENO);
		return (false);
	}
	word = ft_substr(*input, 0, length);
	*input += length;
	return (word && add_token(tokens, TOKEN_WORD, word));
}

static bool	read_operator(const char **input, t_token **tokens)
{
	const char	operator = **input;
	const bool	is_double = (*input)[1] == operator;

	*input += 1 + is_double;
	if (operator == '<' && is_double)
		return (add_token(tokens, TOKEN_HEREDOC, NULL));
	if (operator == '<')
		return (add_token(tokens, TOKEN_INPUT, NULL));
	if (operator == '>' && is_double)
		return (add_token(tokens, TOKEN_APPEND, NULL));
	if (operator == '>')
		return (add_token(tokens, TOKEN_OUTPUT, NULL));
	if (operator == '|' && !is_double)
		return (add_token(tokens, TOKEN_PIPE, NULL));
	g_exit_status = SYNTAX_ERROR;
	ft_putstr_fd("minishell: `&&', `||', `;' and parentheses are not"
		" supported\n", STDERR_FILENO);
	return (false);
}

/* Returns NULL if the line is empty or it cannot be understood. */
t_token	*read_tokens(const char *input)
{
	t_token	*tokens;
	bool	is_valid;

	tokens = NULL;
	is_valid = true;
	while (*input && is_valid)
	{
		if (is_space(*input))
			input++;
		else if (is_separator(input))
			is_valid = read_operator(&input, &tokens);
		else
			is_valid = read_word(&input, &tokens);
	}
	if (!is_valid)
		free_tokens(&tokens);
	return (tokens);
}
