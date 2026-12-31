/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   expand_words.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ngastana <ngastana@student.42urduliz.c     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/04/08 12:04:36 by ngastana          #+#    #+#             */
/*   Updated: 2026/12/30 15:00:00 by ngastana         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"
#include <stdlib.h>

/*
** A $VARIABLE without quotes that turns out empty is not an argument at all:
** the word is left without text.
*/
static bool	expand_token(t_token *token, char **environment,
	bool is_file_name)
{
	const bool	has_quotes = ft_strchr(token->text, '"')
		|| ft_strchr(token->text, '\'');
	char		*expanded_word;

	expanded_word = expand_word(token->text, environment);
	if (!expanded_word)
		return (false);
	free(token->text);
	token->text = expanded_word;
	if (!*expanded_word && !has_quotes && !is_file_name)
	{
		free(token->text);
		token->text = NULL;
	}
	return (true);
}

/* `link` is the pointer that leads to each token. */
static void	remove_words_without_text(t_token **link)
{
	t_token	*token;

	while (*link)
	{
		token = *link;
		if (token->type == TOKEN_WORD && !token->text)
		{
			*link = token->next;
			token->next = NULL;
			free_tokens(&token);
		}
		else
			link = &token->next;
	}
}

bool	expand_words(t_shell *shell)
{
	t_token	*token;
	bool	is_file_name;

	token = shell->tokens;
	is_file_name = false;
	while (token)
	{
		if (token->type == TOKEN_WORD
			&& !expand_token(token, shell->environment, is_file_name))
			return (false);
		is_file_name = is_redirection(token);
		token = token->next;
	}
	remove_words_without_text(&shell->tokens);
	return (true);
}
