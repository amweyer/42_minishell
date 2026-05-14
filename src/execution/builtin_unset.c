/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   builtin_unset.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: cybourge <cybourge@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/28 14:37:33 by cybourge          #+#    #+#             */
/*   Updated: 2025/10/28 15:23:26 by cybourge         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

int	builtin_unset(t_exec *cmd, t_strvect *env)
{
	unsigned int	i;

	i = 1;
	while (cmd->args[i])
	{
		if (env_unset(cmd->args[i], env) < 0)
		{
			err_msg("Unset failed\n");
			return (EXIT_FAILURE);
		}
		i++;
	}
	return (EXIT_SUCCESS);
}
