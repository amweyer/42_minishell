/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   exec_execute_singleton.c                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: cybourge <cybourge@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/17 17:08:29 by cybourge          #+#    #+#             */
/*   Updated: 2025/11/27 09:54:33 by cybourge         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

static void	empty_path_exit(t_exec *cmd)
{
	if (cmd->args[0])
	{
		write(STDERR_FILENO, "'': Command not found\n", 23);
		exit_free(NULL, NULL, 127);
	}
	exit_free(NULL, NULL, EXIT_SUCCESS);
}

static int	exec_execute_single(t_exec *cmd, t_strvect *env)
{
	int	cmd_pid;
	int	ret;

	cmd_pid = fork();
	if (cmd_pid < 0)
		return (perror("EXEC fork failed"), EXIT_FAILURE);
	if (cmd_pid == 0)
	{
		if (cmd->rdr_lst != NULL)
		{
			ret = cmd_tree_execute(cmd->rdr_lst, env);
			if (ret != EXIT_SUCCESS)
				exit_free(NULL, NULL, ret);
		}
		if (cmd->path != NULL)
			exec_simple_cmd(cmd, env->array);
		empty_path_exit(cmd);
	}
	if (waitpid(cmd_pid, &ret, 0) < 0)
		return (perror("EXEC Waitpid"), EXIT_FAILURE);
	if (WIFEXITED(ret))
		return (WEXITSTATUS(ret));
	else if (WIFSIGNALED(ret))
		return (128 + WTERMSIG(ret));
	return (EXIT_FAILURE);
}

int	exec_execute_singleton(t_exec *cmd, t_strvect *env)
{
	if (is_builtin(cmd))
		return (exec_execute_builtin(cmd, env));
	else
		return (exec_execute_single(cmd, env));
}
