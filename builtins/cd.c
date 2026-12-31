/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cd.c                                               :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: emunoz <emunoz@student.42urduliz.com>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/04/30 17:32:21 by ngastana          #+#    #+#             */
/*   Updated: 2026/12/30 15:00:00 by emunoz           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"
#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

/* `name` includes the equals sign. */
static void	remember_folder(t_shell *shell, const char *name,
	const char *folder)
{
	char	*variable;

	if (!folder)
		return ;
	variable = ft_strjoin(name, folder);
	if (variable)
		set_and_export(shell, variable);
	free(variable);
}

/* "cd" goes home and "cd -" to the previous folder. */
static const char	*choose_folder(t_shell *shell, const char *argument)
{
	const char	*folder;

	if (argument && ft_strncmp(argument, "-", 2) == 0)
	{
		folder = get_value("OLDPWD", shell->environment);
		if (folder)
			printf("%s\n", folder);
		else
			print_error("cd", "OLDPWD not set", EXIT_FAILURE);
		return (folder);
	}
	if (argument && ft_strncmp(argument, "--", 3) != 0)
		return (argument);
	folder = get_value("HOME", shell->environment);
	if (!folder)
		print_error("cd", "HOME not set", EXIT_FAILURE);
	return (folder);
}

int	run_cd(t_shell *shell, char **arguments)
{
	const char	*folder;
	char		*old_folder;
	char		*new_folder;

	if (arguments[1] && arguments[2])
		return (print_error("cd", "too many arguments", EXIT_FAILURE));
	folder = choose_folder(shell, arguments[1]);
	if (!folder)
		return (EXIT_FAILURE);
	old_folder = getcwd(NULL, 0);
	if (chdir(folder) != 0)
	{
		free(old_folder);
		return (print_error(folder, strerror(errno), EXIT_FAILURE));
	}
	new_folder = getcwd(NULL, 0);
	remember_folder(shell, "OLDPWD=", old_folder);
	remember_folder(shell, "PWD=", new_folder);
	free(old_folder);
	free(new_folder);
	return (EXIT_SUCCESS);
}
