/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ngastana <ngastana@student.42urduliz.c     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/04/25 18:03:12 by ngastana          #+#    #+#             */
/*   Updated: 2026/12/30 15:00:00 by ngastana         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

/* Writes "minishell: where: what" and returns the status it is given. */
int	print_error(const char *where, const char *what, int status)
{
	fflush(stdout);
	ft_putstr_fd("minishell: ", STDERR_FILENO);
	ft_putstr_fd((char *)where, STDERR_FILENO);
	ft_putstr_fd(": ", STDERR_FILENO);
	ft_putstr_fd((char *)what, STDERR_FILENO);
	ft_putstr_fd("\n", STDERR_FILENO);
	return (status);
}

void	free_list(char **list)
{
	int	index;

	index = 0;
	while (list && list[index])
		free(list[index++]);
	free(list);
}

/* Returns NULL if either of them is NULL: then there was no memory. */
char	*join_and_free(char *first, char *second)
{
	char	*joined;

	joined = NULL;
	if (first && second)
		joined = ft_strjoin(first, second);
	free(first);
	free(second);
	return (joined);
}
