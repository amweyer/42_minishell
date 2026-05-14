/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   builtin_cd.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: cybourge <cybourge@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/28 11:47:40 by cybourge          #+#    #+#             */
/*   Updated: 2025/11/19 11:45:49 by cybourge         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

static int	cd_home(t_strvect *env)
{
	char	*home;
	char	*oldwd;

	home = env_get("HOME", env);
	oldwd = NULL;
	if (home == NULL || ft_strlen(home) == 0)
		return (0);
	oldwd = getcwd(NULL, 0);
	if (chdir(home) < 0)
		return (perror("cd:"), free(oldwd), EXIT_FAILURE);
	if (env_set("PWD", home, 1, env) < 0)
		err_msg("cd: Could not set $PWD\n");
	if (!oldwd || env_set("OLDPWD", oldwd, 1, env) < 0)
		err_msg("cd: Could not set $OLDPWD\n");
	return (free(oldwd), EXIT_SUCCESS);
}

static int	cd_start(t_exec *cmd, t_strvect *env)
{
	char	*home;

	home = env_get("HOME", env);
	if (cmd->args[1] == NULL && (home == NULL || ft_strlen(home) == 0))
		return (EXIT_SUCCESS);
	if (cmd->args[1] == NULL)
		return (cd_home(env));
	if (ft_strlen(cmd->args[1]) == 0)
		return (EXIT_SUCCESS);
	if (cmd->args[2] != NULL)
		return (err_msg("cd: Too many arguments\n"), EXIT_FAILURE);
	return (-1);
}

int	builtin_cd(t_exec *cmd, t_strvect *env)
{
	char	*curpath;
	char	*oldwd;
	int		ret;

	oldwd = NULL;
	ret = cd_start(cmd, env);
	if (ret >= 0)
		return (ret);
	curpath = cmd->args[1];
	oldwd = getcwd(NULL, 0);
	if (chdir(curpath) < 0)
		return (perror("cd: chdir failed"), free(oldwd), EXIT_FAILURE);
	curpath = getcwd(NULL, 0);
	if (!curpath)
		return (perror("cd: getcwd failed"), free(oldwd), EXIT_FAILURE);
	if (env_set("PWD", curpath, 1, env) < 0)
		err_msg("cd: Could not set $PWD\n");
	if (!oldwd || env_set("OLDPWD", oldwd, 1, env) < 0)
		err_msg("cd: Could not set $OLDPWD\n");
	return (free(curpath), free(oldwd), EXIT_SUCCESS);
}
