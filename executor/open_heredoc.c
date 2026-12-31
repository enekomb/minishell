/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   open_heredoc.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: emunoz <emunoz@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/02/21 12:00:00 by emunoz            #+#    #+#             */
/*   Updated: 2026/12/30 15:00:00 by emunoz           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"
#include <errno.h>
#include <fcntl.h>
#include <stdlib.h>
#include <unistd.h>

#define PATH_START "/tmp/.minishell_heredoc_"

static bool	write_file(const char *path, const char *text)
{
	const int	file = open(path, O_CREAT | O_EXCL | O_WRONLY, 0600);

	if (file < 0)
		return (false);
	ft_putstr_fd((char *)text, file);
	close(file);
	return (true);
}

/*
** A temporary file and not a pipe: a long text would fill the pipe and block
** the shell. It is deleted as soon as it is open, so nothing is left behind.
*/
int	open_heredoc(const char *text)
{
	char	*path;
	int		file;
	int		open_error;

	path = join_and_free(ft_strdup(PATH_START), ft_itoa(getpid()));
	if (!path)
		return (-1);
	file = -1;
	if (write_file(path, text))
	{
		file = open(path, O_RDONLY);
		open_error = errno;
		unlink(path);
		errno = open_error;
	}
	free(path);
	return (file);
}
