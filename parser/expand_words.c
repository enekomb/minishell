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

/* Without quotes, each word of the value is an argument, and none is none. */
static bool	set_words(t_token *token, char **words)
{
	t_token *const	next = token->next;
	bool			is_done;
	int				index;

	token->next = NULL;
	token->text = words[0];
	is_done = true;
	index = 1;
	while (words[0] && words[index])
	{
		is_done = add_token(&token, TOKEN_WORD, words[index]) && is_done;
		index++;
	}
	while (token->next)
		token = token->next;
	token->next = next;
	free(words);
	return (is_done);
}

static bool	expand_token(t_token *token, char **environment, bool is_split)
{
	const bool	has_quotes = ft_strchr(token->text, '"')
		|| ft_strchr(token->text, '\'');
	char		*text;
	char		**words;

	text = expand_word(token->text, environment, is_split);
	free(token->text);
	token->text = text;
	if (!text || !is_split || (!*text && has_quotes))
		return (text != NULL);
	words = ft_split(text, WORD_END);
	free(text);
	token->text = NULL;
	return (words && set_words(token, words));
}

/* "export A=$B" keeps the spaces of B, as bash does. */
static bool	is_export_value(const t_token *command, const char *text)
{
	return (command && command->text && ft_strchr(text, '=')
		&& ft_strncmp(command->text, "export", sizeof("export")) == 0);
}

/* `command` is the first word of each command. */
bool	expand_words(t_shell *shell)
{
	t_token	*token;
	t_token	*next;
	t_token	*command;
	bool	is_file_name;

	token = shell->tokens;
	command = NULL;
	is_file_name = false;
	while (token)
	{
		next = token->next;
		if (token->type == TOKEN_WORD && !expand_token(token,
				shell->environment, !is_file_name
				&& !is_export_value(command, token->text)))
			return (false);
		if (token->type == TOKEN_PIPE)
			command = NULL;
		else if (token->type == TOKEN_WORD && !is_file_name && !command)
			command = token;
		is_file_name = is_redirection(token);
		token = next;
	}
	return (true);
}
