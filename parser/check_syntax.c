/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   check_syntax.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: emunoz <emunoz@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/02/21 12:00:00 by emunoz            #+#    #+#             */
/*   Updated: 2026/12/30 15:00:00 by emunoz           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"
#include <unistd.h>

/* Without a token, what is not expected is the end of the line. */
static bool	refuse(const t_token *token)
{
	static char	*names[] = {"word", "|", "<", ">", ">>", "<<"};
	char		*name;

	name = "newline";
	if (token)
		name = names[token->type];
	g_exit_status = SYNTAX_ERROR;
	ft_putstr_fd("minishell: syntax error near unexpected token `",
		STDERR_FILENO);
	ft_putstr_fd(name, STDERR_FILENO);
	ft_putstr_fd("'\n", STDERR_FILENO);
	return (false);
}

/* A pipe needs a command on each side; a redirection, a word after it. */
bool	check_syntax(const t_token *token)
{
	if (token && token->type == TOKEN_PIPE)
		return (refuse(token));
	while (token)
	{
		if (token->type == TOKEN_PIPE
			&& (!token->next || token->next->type == TOKEN_PIPE))
			return (refuse(token->next));
		if (is_redirection(token)
			&& (!token->next || token->next->type != TOKEN_WORD))
			return (refuse(token->next));
		token = token->next;
	}
	return (true);
}
