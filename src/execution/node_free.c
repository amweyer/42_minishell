/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   node_free.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: cybourge <cybourge@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/15 14:25:53 by cybourge          #+#    #+#             */
/*   Updated: 2025/10/15 14:26:16 by cybourge         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

void	node_free(t_cmd_tree *tree)
{
	t_node	*node;

	node = (t_node *)tree;
	if (tree->type == SSHELL_CMD)
	{
		cmd_tree_free(node->l);
		redir_free(node->r);
	}
	else
	{
		cmd_tree_free(node->l);
		cmd_tree_free(node->r);
	}
	free(node);
}
