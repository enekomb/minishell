/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   expand_word.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ngastana <ngastana@student.42urduliz.c     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/04/08 12:04:36 by ngastana          #+#    #+#             */
/*   Updated: 2026/12/30 15:00:00 by ngastana         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"
#include <stdlib.h>

static char	*expand_and_free(char *text, char **environment)
{
	char	*expanded;

	if (!text || !environment)
		return (text);
	expanded = expand_variables(text, environment);
	free(text);
	return (expanded);
}

/* The words of a line have no spaces: these come from a variable. */
static char	*mark_word_ends(char *text)
{
	size_t	index;

	index = 0;
	while (text && text[index])
	{
		if (is_space(text[index]))
			text[index] = WORD_END;
		index++;
	}
	return (text);
}

/* Text up to the next quote. A $ just before a quote disappears. */
static char	*read_plain_piece(const char *word, size_t *position,
	char **environment, bool is_split)
{
	const size_t	start = *position;
	size_t			length;
	char			*text;

	while (word[*position] && !is_quote(word[*position]))
		(*position)++;
	length = *position - start;
	if (environment && word[*position] && word[*position - 1] == '$')
		length--;
	text = expand_and_free(ft_substr(word, start, length), environment);
	if (is_split)
		return (mark_word_ends(text));
	return (text);
}

/* Inside single quotes nothing is replaced. */
static char	*read_quoted_piece(const char *word, size_t *position,
	char **environment)
{
	const char	quote = word[*position];
	size_t		start;
	char		*text;

	(*position)++;
	start = *position;
	while (word[*position] && word[*position] != quote)
		(*position)++;
	text = ft_substr(word, start, *position - start);
	if (word[*position])
		(*position)++;
	if (quote == '\'')
		return (text);
	return (expand_and_free(text, environment));
}

/* ~ is the home directory only at the start, alone or before a slash. */
static char	*read_home(const char *word, size_t *position, char **environment)
{
	const char	*home;

	if (!environment || word[0] != '~' || (word[1] && word[1] != '/'))
		return (ft_strdup(""));
	home = get_value("HOME", environment);
	if (!home)
		return (ft_strdup(""));
	(*position)++;
	return (ft_strdup(home));
}

/*
** Without environment it only removes the quotes. With `is_split`, WORD_END
** takes the place of the spaces that are not inside quotes.
*/
char	*expand_word(const char *word, char **environment, bool is_split)
{
	char	*result;
	char	*piece;
	size_t	position;

	position = 0;
	result = read_home(word, &position, environment);
	while (result && word[position])
	{
		if (is_quote(word[position]))
			piece = read_quoted_piece(word, &position, environment);
		else
			piece = read_plain_piece(word, &position, environment,
					is_split);
		result = join_and_free(result, piece);
	}
	return (result);
}
