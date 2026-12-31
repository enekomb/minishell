/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   read_heredocs.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ngastana <ngastana@student.42urduliz.c     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/04/28 11:41:15 by ngastana          #+#    #+#             */
/*   Updated: 2026/12/30 15:00:00 by ngastana         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <readline/readline.h>

#define PROMPT "\001\033[1m\002\001\033[38;5;226m\002> \001\033[0m\002"

static char	*add_line(char *text, char *line, char **environment)
{
	char	*expanded_line;

	if (environment)
	{
		expanded_line = expand_variables(line, environment);
		free(line);
		line = expanded_line;
	}
	return (join_and_free(join_and_free(text, line), ft_strdup("\n")));
}

/* Reads until the delimiter or Ctrl+D. Without environment, $VAR stays. */
static char	*read_until(const char *delimiter, char **environment)
{
	char	*text;
	char	*line;
	size_t	size;

	size = ft_strlen(delimiter) + 1;
	text = ft_strdup("");
	while (text)
	{
		line = readline(PROMPT);
		if (!line || ft_strncmp(line, delimiter, size) == 0)
		{
			free(line);
			return (text);
		}
		text = add_line(text, line, environment);
	}
	return (NULL);
}

/* A delimiter with quotes means that the variables are not replaced. */
static char	*read_heredoc(const char *word, char **environment)
{
	char	*delimiter;
	char	*text;

	delimiter = expand_word(word, NULL, false);
	if (!delimiter)
		return (NULL);
	if (ft_strchr(word, '\'') || ft_strchr(word, '"'))
		environment = NULL;
	text = read_until(delimiter, environment);
	free(delimiter);
	return (text);
}

/* Ctrl+C closes the input, so it has to be opened again afterwards. */
static bool	read_one_heredoc(t_shell *shell, t_token *token)
{
	const int	saved_input = dup(STDIN_FILENO);
	const int	saved_status = g_exit_status;
	bool		is_interrupted;

	g_exit_status = EXIT_SUCCESS;
	listen_to_signals_in_heredoc();
	token->heredoc = read_heredoc(token->next->text, shell->environment);
	listen_to_signals_at_prompt();
	dup2(saved_input, STDIN_FILENO);
	close(saved_input);
	is_interrupted = g_exit_status == INTERRUPTED;
	if (!is_interrupted)
		g_exit_status = saved_status;
	return (token->heredoc && !is_interrupted);
}

bool	read_heredocs(t_shell *shell)
{
	t_token	*token;

	token = shell->tokens;
	while (token)
	{
		if (token->type == TOKEN_HEREDOC && !read_one_heredoc(shell, token))
			return (false);
		token = token->next;
	}
	return (true);
}
