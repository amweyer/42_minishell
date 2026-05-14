/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   exec_execute.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: cybourge <cybourge@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/24 12:27:35 by cybourge          #+#    #+#             */
/*   Updated: 2025/11/18 12:03:30 by cybourge         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

/*
static int	exec_execute_cmd(t_exec *cmd, t_strvect *env)
{
	int	ret;

	if (cmd->rdr_lst != NULL)
	{
		ret = cmd_tree_execute(cmd->rdr_lst, env);
		if (ret != EXIT_SUCCESS)
			exit_free(NULL, NULL, ret);
	}
	if (cmd->path != NULL)
		exec_simple_cmd(cmd, env->array);
	exit_free(NULL, NULL, EXIT_SUCCESS);
	return (0);
}
*/

int	exec_execute(t_exec *cmd, t_strvect *env)
{
	if (is_builtin(cmd))
		return (exec_execute_builtin(cmd, env));
	else
		return (exec_execute_singleton(cmd, env));
}
