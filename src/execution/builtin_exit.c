/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   builtin_exit.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: cybourge <cybourge@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/28 14:51:17 by cybourge          #+#    #+#             */
/*   Updated: 2025/11/17 12:30:39 by cybourge         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

int	builtin_exit(t_exec *cmd)
{
	int	code;

	if (array_len(cmd->args) > 2)
	{
		err_msg("Invalid number of arguments\n");
		exit_free(NULL, NULL, EXIT_FAILURE);
	}
	if (cmd->args[1] == NULL)
		code = 0;
	else
	{
		if (is_number(cmd->args[1]))
			code = ft_atoi(cmd->args[1]);
		else
		{
			err_msg("exit: Invalid exit code\n");
			code = 1;
		}
	}
	if (std_fds(RESTORE) < 0)
		code = 1;
	exit_free(NULL, NULL, code % 255);
	return (EXIT_SUCCESS);
}
