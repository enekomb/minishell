/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   arguments.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ngastana <ngastana@student.42urduliz.c     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/04/04 12:59:42 by ngastana          #+#    #+#             */
/*   Updated: 2026/12/30 15:00:00 by ngastana         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

static int	count_tokens(const t_token *token)
{
	int	count;

	count = 0;
	while (token && token->type != TOKEN_PIPE)
	{
		count++;
		token = token->next;
	}
	return (count);
}

/* The words of one command, without its redirections. */
char	**collect_arguments(const t_token *token)
{
	char	**arguments;
	int		count;

	arguments = ft_calloc(count_tokens(token) + 1, sizeof(char *));
	count = 0;
	while (arguments && token && token->type != TOKEN_PIPE)
	{
		if (is_redirection(token))
			token = token->next;
		else if (token->text)
			arguments[count++] = ft_strdup(token->text);
		token = token->next;
	}
	return (arguments);
}
