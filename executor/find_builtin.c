/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   find_builtin.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: emunoz <emunoz@student.42urduliz.com>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/04/16 15:25:08 by ngastana          #+#    #+#             */
/*   Updated: 2026/12/30 15:00:00 by emunoz           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

/* Returns NULL if the command is not one of ours. */
t_builtin	find_builtin(const char *name)
{
	static const char		*names[] = {"cd", "echo", "env", "exit", "export",
		"pwd", "unset", NULL};
	static const t_builtin	builtins[] = {run_cd, run_echo, run_env, run_exit,
		run_export, run_pwd, run_unset, NULL};
	int						index;

	index = 0;
	while (names[index]
		&& ft_strncmp(names[index], name, ft_strlen(name) + 1) != 0)
		index++;
	return (builtins[index]);
}
