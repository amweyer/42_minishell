/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cmd_tree_display.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: amweyer <amweyer@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/15 14:46:25 by cybourge          #+#    #+#             */
/*   Updated: 2025/10/30 14:04:19 by amweyer          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

static void	redir_display(t_cmd_tree *tree)
{
	t_redir	*rdr;
	int		flags;

	rdr = (t_redir *) tree;
	flags = (O_WRONLY | O_CREAT | O_APPEND);
	while (rdr != NULL)
	{
		if (rdr->type == RDR_CMD)
		{
			if (rdr->fd == STDIN_FILENO)
				printf("<");
			else if (rdr->fd == STDOUT_FILENO && rdr->mode == flags)
				printf(">>");
			else
				printf(">");
		}
		else if (rdr->type == HD_CMD)
			printf("<<");
		printf("%s ", rdr->filename);
		rdr = rdr->next;
	}
}

static void	exec_display(t_cmd_tree *tree)
{
	t_exec	*exec;
	int		i;

	exec = (t_exec *) tree;
	if (ft_strlen(exec->name) > 0)
		i = 1;
	else
		i = 0;
	printf("[EXEC ");
	printf("%s ", exec->path);
	while (exec->args[i] != NULL)
	{
		printf("|%s| ", exec->args[i]);
		i++;
	}
	redir_display(exec->rdr_lst);
	printf("]");
}

static void	node_display(t_cmd_tree *tree)
{
	t_node	*node;

	node = (t_node *) tree;
	printf("(");
	if (node->type == PIPE_CMD)
		printf("| ");
	else if (node->type == OR_CMD)
		printf ("|| ");
	else if (node->type == AND_CMD)
		printf("&& ");
	else if (node->type == SSHELL_CMD)
		printf("SS: ");
	else
		printf("NONONO\n");
	cmd_tree_display(node->l);
	cmd_tree_display(node->r);
	printf(")");
}

void	cmd_tree_display(t_cmd_tree *tree)
{
	if (!tree)
		return ;
	if (tree->type == INVALID_CMD)
	{
		write(STDERR_FILENO, "MISTAKES\n", 9);
		return ;
	}
	else if (tree->type == EXEC_CMD)
		return (exec_display(tree));
	else if (tree->type == RDR_CMD || tree->type == HD_CMD)
		return (redir_display(tree));
	else
		return (node_display(tree));
}
