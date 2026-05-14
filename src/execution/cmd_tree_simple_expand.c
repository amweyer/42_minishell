/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cmd_tree_simple_expand.c                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: amweyer <amweyer@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/24 09:47:48 by cybourge          #+#    #+#             */
/*   Updated: 2025/11/07 17:17:15 by amweyer          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

static int	node_simple_expand(t_node *tree, t_minishell *ms);
static int	subshell_simple_expand(t_node *tree, t_minishell *ms);
static int	redir_simple_expand(t_redir *rdr, t_minishell *ms);
static int	heredoc_simple_expand(t_redir *hd, t_minishell *ms);

static int	node_simple_expand(t_node *tree, t_minishell *ms)
{
	if (cmd_tree_simple_expand(tree->l, ms) < 0)
		return (-1);
	if (cmd_tree_simple_expand(tree->r, ms) < 0)
		return (-1);
	return (0);
}

static int	subshell_simple_expand(t_node *tree, t_minishell *ms)
{
	if (cmd_tree_simple_expand(tree->l, ms) < 0)
		return (-1);
	if (cmd_tree_simple_expand(tree->r, ms) < 0)
		return (-1);
	return (0);
}

static int	redir_simple_expand(t_redir *rdr, t_minishell *ms)
{
	if (expansion_filename(rdr, ms) < 0)
		return (-1);
	return (0);
}

static int	heredoc_simple_expand(t_redir *hd, t_minishell *ms)
{
	if (expansion_heredoc(hd, ms) < 0)
		return (-1);
	return (0);
}

int	cmd_tree_simple_expand(t_cmd_tree *tree, t_minishell *ms)
{
	if (!tree)
		return (0);
	if (tree->type >= PIPE_CMD && tree->type <= OR_CMD)
		return (node_simple_expand((t_node *)tree, ms));
	else if (tree->type == SSHELL_CMD)
		return (subshell_simple_expand((t_node *)tree, ms));
	else if (tree->type == EXEC_CMD)
		return (exec_simple_expand((t_exec *)tree, ms));
	else if (tree->type == RDR_CMD)
		return (redir_simple_expand((t_redir *)tree, ms));
	else if (tree->type == HD_CMD)
		return (heredoc_simple_expand((t_redir *)tree, ms));
	else
	{
		err_msg("EXPANSION ERROR\n");
		return (-1);
	}
}
