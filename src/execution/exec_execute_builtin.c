/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   exec_execute_builtin.c                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: cybourge <cybourge@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/17 17:10:34 by cybourge          #+#    #+#             */
/*   Updated: 2025/11/17 17:10:47 by cybourge         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

int	exec_execute_builtin(t_exec *cmd, t_strvect *env)
{
	int	ret;

	if (std_fds(SAVE) < 0)
		exit_free(NULL, NULL, EXIT_FAILURE);
	ret = cmd_tree_execute(cmd->rdr_lst, env);
	if (ret != EXIT_SUCCESS)
		return (std_fds(RESTORE), EXIT_FAILURE);
	if (ft_strcmp(cmd->name, "echo") == 0)
		ret = builtin_echo(cmd);
	else if (ft_strcmp(cmd->name, "cd") == 0)
		ret = builtin_cd(cmd, env);
	else if (ft_strcmp(cmd->name, "pwd") == 0)
		ret = builtin_pwd(env);
	else if (ft_strcmp(cmd->name, "export") == 0)
		ret = builtin_export(cmd, env);
	else if (ft_strcmp(cmd->name, "unset") == 0)
		ret = builtin_unset(cmd, env);
	else if (ft_strcmp(cmd->name, "env") == 0)
		ret = builtin_env(env);
	else if (ft_strcmp(cmd->name, "exit") == 0)
		ret = builtin_exit(cmd);
	if (std_fds(RESTORE) < 0)
		exit_free(NULL, NULL, EXIT_FAILURE);
	return (ret);
}
