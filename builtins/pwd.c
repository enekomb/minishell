/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   pwd.c                                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ngastana <ngastana@student.42urduliz.c     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/04/16 16:25:46 by ngastana          #+#    #+#             */
/*   Updated: 2026/12/30 15:00:00 by ngastana         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"
#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

int	run_pwd(t_shell *shell, char **arguments)
{
	char	*folder;

	(void)shell;
	(void)arguments;
	folder = getcwd(NULL, 0);
	if (!folder)
		return (print_error("pwd", strerror(errno), EXIT_FAILURE));
	printf("%s\n", folder);
	free(folder);
	return (EXIT_SUCCESS);
}
