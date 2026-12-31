/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   tokens.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: emunoz <emunoz@student.42urduliz.com>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/04/05 11:48:04 by ngastana          #+#    #+#             */
/*   Updated: 2026/12/30 15:00:00 by emunoz           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"
#include <stdlib.h>

/* Adds it at the end. The token keeps the text, or frees it if it fails. */
bool	add_token(t_token **tokens, t_token_type type, char *text)
{
	t_token	*token;

	token = ft_calloc(1, sizeof(t_token));
	if (!token)
	{
		free(text);
		return (false);
	}
	token->type = type;
	token->text = text;
	while (*tokens)
		tokens = &(*tokens)->next;
	*tokens = token;
	return (true);
}

void	free_tokens(t_token **tokens)
{
	t_token	*next;

	while (*tokens)
	{
		next = (*tokens)->next;
		free((*tokens)->text);
		free((*tokens)->heredoc);
		free(*tokens);
		*tokens = next;
	}
}

bool	is_redirection(const t_token *token)
{
	return (token->type == TOKEN_INPUT || token->type == TOKEN_OUTPUT
		|| token->type == TOKEN_APPEND || token->type == TOKEN_HEREDOC);
}

/* The command after the next pipe, or NULL if there are no more. */
t_token	*find_next_command(t_token *token)
{
	while (token && token->type != TOKEN_PIPE)
		token = token->next;
	if (!token)
		return (NULL);
	return (token->next);
}
