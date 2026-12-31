/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   redirections.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ngastana <ngastana@student.42urduliz.c     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/05/05 16:26:43 by ngastana          #+#    #+#             */
/*   Updated: 2026/12/30 15:00:00 by ngastana         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"
#include <errno.h>
#include <fcntl.h>
#include <string.h>
#include <unistd.h>

#define NEW_FILE_PERMISSIONS 0644

static int	open_redirection(const t_token *token)
{
	const char	*path = token->next->text;

	if (token->type == TOKEN_HEREDOC)
		return (open_heredoc(token->heredoc));
	if (token->type == TOKEN_INPUT)
		return (open(path, O_RDONLY));
	if (token->type == TOKEN_APPEND)
		return (open(path, O_CREAT | O_APPEND | O_WRONLY,
				NEW_FILE_PERMISSIONS));
	return (open(path, O_CREAT | O_TRUNC | O_WRONLY, NEW_FILE_PERMISSIONS));
}

static bool	apply_redirection(const t_token *token)
{
	const int	file = open_redirection(token);

	if (file < 0)
	{
		print_error(token->next->text, strerror(errno), 0);
		return (false);
	}
	if (token->type == TOKEN_INPUT || token->type == TOKEN_HEREDOC)
		dup2(file, STDIN_FILENO);
	else
		dup2(file, STDOUT_FILENO);
	close(file);
	return (true);
}

/* From left to right: if there are several, the last one wins. */
bool	apply_redirections(const t_token *token)
{
	while (token && token->type != TOKEN_PIPE)
	{
		if (is_redirection(token) && !apply_redirection(token))
			return (false);
		token = token->next;
	}
	return (true);
}
