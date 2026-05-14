/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   exec_simple_cmd.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: cybourge <cybourge@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/17 17:11:43 by cybourge          #+#    #+#             */
/*   Updated: 2025/11/17 17:24:44 by cybourge         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

void	exec_simple_cmd(t_exec *cmd, char **env)
{
	struct stat	finfo;

	if (stat(cmd->path, &finfo) < 0)
	{
		err_msg_line("Command not found: ", cmd->name, "\n");
		exit_free(NULL, NULL, 127);
	}
	if (S_ISREG(finfo.st_mode) && access(cmd->path, X_OK))
	{
		err_msg_line("minishell: ", cmd->path, " : Permission denied\n");
		exit_free(NULL, NULL, 126);
	}
	else if (S_ISDIR(finfo.st_mode))
	{
		err_msg_line("minishell: ", cmd->path, " : Is a directory\n");
		exit_free(NULL, NULL, 126);
	}
	if (execve(cmd->path, cmd->args, env) < 0)
		perror("execve");
	exit_free(NULL, NULL, EXIT_FAILURE);
}
