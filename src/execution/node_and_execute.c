/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   node_and_execute.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: cybourge <cybourge@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/24 11:57:45 by cybourge          #+#    #+#             */
/*   Updated: 2025/10/28 12:49:45 by cybourge         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

int	node_and_execute(t_node *cmd, t_strvect *env)
{
	int	ret;

	ret = cmd_tree_execute(cmd->l, env);
	if (ret != EXIT_SUCCESS)
		return (ret);
	return (cmd_tree_execute(cmd->r, env));
}
