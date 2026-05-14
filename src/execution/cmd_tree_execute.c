/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cmd_tree_execute.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: cybourge <cybourge@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/24 11:26:38 by cybourge          #+#    #+#             */
/*   Updated: 2025/11/18 11:33:01 by cybourge         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

int	cmd_tree_execute(t_cmd_tree *tree, t_strvect *env)
{
	if (!tree)
		return (EXIT_SUCCESS);
	if (g_ret_code != 0)
		return (g_ret_code);
	if (tree->type == PIPE_CMD)
		return (node_pipe_execute((t_node *) tree, env));
	if (tree->type == AND_CMD)
		return (node_and_execute((t_node *) tree, env));
	if (tree->type == OR_CMD)
		return (node_or_execute((t_node *) tree, env));
	if (tree->type == SSHELL_CMD)
		return (node_subshell_execute((t_node *) tree, env));
	if (tree->type == EXEC_CMD)
		return (exec_execute((t_exec *) tree, env));
	if (tree->type == RDR_CMD)
		return (redir_execute((t_redir *) tree, env));
	if (tree->type == HD_CMD)
		return (redir_heredoc_execute((t_redir *) tree, env));
	else
	{
		err_msg("EXECUTION ERROR\n");
		return (EXIT_FAILURE);
	}
}
