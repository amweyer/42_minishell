/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cmd_tree_free.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: cybourge <cybourge@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/15 13:58:04 by cybourge          #+#    #+#             */
/*   Updated: 2025/10/16 08:31:08 by cybourge         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

void	cmd_tree_free(t_cmd_tree *tree)
{
	if (tree->type == INVALID_CMD)
		return ;
	else if (tree->type == EXEC_CMD)
		return (exec_free(tree));
	else if (tree->type == RDR_CMD || tree->type == HD_CMD)
		return (redir_free(tree));
	else
		return (node_free(tree));
}
