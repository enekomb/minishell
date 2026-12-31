/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   run_command.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ngastana <ngastana@student.42urduliz.c     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/04/04 12:59:42 by ngastana          #+#    #+#             */
/*   Updated: 2026/12/30 15:00:00 by ngastana         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"
#include <dirent.h>
#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

#define CANNOT_RUN 126
#define NOT_FOUND 127

/* Tries the name in each folder of PATH. Returns NULL if it is in none. */
static char	*search_in_folders(const char *name, char **folders)
{
	char	*path;
	int		index;

	index = 0;
	while (*name && folders && folders[index])
	{
		path = join_and_free(ft_strjoin(folders[index], "/"), ft_strdup(name));
		if (path && access(path, X_OK) == 0)
			return (path);
		free(path);
		index++;
	}
	return (NULL);
}

static char	*find_program(const char *name, char **environment)
{
	const char	*path_variable = get_value("PATH", environment);
	char		**folders;
	char		*path;

	if (ft_strchr(name, '/') || !path_variable)
		return (ft_strdup(name));
	folders = ft_split(path_variable, ':');
	path = search_in_folders(name, folders);
	free_list(folders);
	return (path);
}

/* execve does not tell folders from files without permission. */
static int	explain_failure(const char *name, const char *path)
{
	const int	reason = errno;
	DIR			*folder;

	folder = opendir(path);
	if (folder)
	{
		closedir(folder);
		return (print_error(name, "Is a directory", CANNOT_RUN));
	}
	if (reason == ENOENT)
		return (print_error(name, "No such file or directory", NOT_FOUND));
	return (print_error(name, "Permission denied", CANNOT_RUN));
}

/* Runs in its own process and never returns. */
void	run_command(t_shell *shell, char **arguments)
{
	const t_builtin	builtin = find_builtin(arguments[0]);
	char			*path;
	int				status;

	if (builtin)
	{
		status = builtin(shell, arguments);
		fflush(stdout);
		exit(status);
	}
	path = find_program(arguments[0], shell->environment);
	if (!path)
		exit(print_error(arguments[0], "command not found", NOT_FOUND));
	execve(path, arguments, shell->environment);
	exit(explain_failure(arguments[0], path));
}
