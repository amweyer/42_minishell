/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cmd_tree_full_display.c                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: cybourge <cybourge@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/16 18:13:22 by amweyer           #+#    #+#             */
/*   Updated: 2025/10/24 14:43:02 by cybourge         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

void	redir_display(t_redir *redir, int depth, int pipe_aff[])
{
	print_indent(depth, pipe_aff, ("REDIR_LIST:\n"));
	while (redir)
	{
		print_indent(depth, pipe_aff, "↳  ");
		print_redir(redir);
		printf(" \"%s\" \n", redir->filename);
		redir = redir->next;
	}
}

void	exec_display(t_exec *tree, int depth, int pipe_aff[])
{
	int		i;
	t_token	*arg;

	arg = tree->arg_lst;
	print_indent(depth, pipe_aff, "EXEC_CMD:\n");
	i = 0;
	while (arg)
	{
		print_indent(depth, pipe_aff, NULL);
		printf("  argv[%d] = %s\n", i++, arg->raw);
		arg = arg->next;
	}
	redir_display((t_redir *)tree->rdr_lst, depth, pipe_aff);
}

void	infix_display(t_node *tree, int depth, int pipe_aff[])
{
	print_indent(depth, pipe_aff, NULL);
	if (tree->type == PIPE_CMD)
		printf("PIPE_CMD:\n");
	if (tree->type == AND_CMD)
		printf("AND_CMD:\n");
	if (tree->type == OR_CMD)
		printf("OR_CMD:\n");
	print_indent(depth, pipe_aff, "├── Left\n");
	pipe_aff[depth] = 1;
	cmd_tree_full_display(tree->l, depth + 1, pipe_aff);
	print_indent(depth, pipe_aff, "└── Right\n");
	pipe_aff[depth] = 0;
	cmd_tree_full_display(tree->r, depth + 1, pipe_aff);
}

void	subshell_display(t_node *tree, int depth, int pipe_aff[])
{
	print_indent(depth, pipe_aff, "SSHELL_CMD:\n");
	print_indent(depth, pipe_aff, "├── Left\n");
	pipe_aff[depth] = 1;
	cmd_tree_full_display(tree->l, depth + 1, pipe_aff);
	print_indent(depth, pipe_aff, "└── Right\n");
	pipe_aff[depth] = 0;
	redir_display((t_redir *)tree->r, depth + 1, pipe_aff);
}

void	cmd_tree_full_display(t_cmd_tree *tree, int depth, int pipe_aff[])
{
	if (!tree)
	{
		printf("Error: no tree found\n");
		return ;
	}
	if (tree->type == EXEC_CMD)
		exec_display((t_exec *)tree, depth, pipe_aff);
	if (is_cmd_infix(tree->type))
		infix_display((t_node *)tree, depth, pipe_aff);
	if (tree->type == SSHELL_CMD)
		subshell_display((t_node *)tree, depth, pipe_aff);
}

// > ( cd /tmp && ls | grep '\.log' ) > /home/user/tmp_logs.txt