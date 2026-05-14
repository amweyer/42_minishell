/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   exec_simple_expand.c                               :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: cybourge <cybourge@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/04 09:10:43 by cybourge          #+#    #+#             */
/*   Updated: 2025/11/26 14:16:57 by cybourge         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

static int	exec_set_name(t_exec *tree)
{
	if (tree->args[0])
	{
		tree->name = ft_strdup(tree->args[0]);
		if (!tree->name)
			return (-1);
	}
	return (0);
}

static int	exec_set_path(t_exec *tree, t_minishell *ms)
{
	if (ft_strlen(tree->name) > 0)
	{
		tree->path = exec_get_path(tree->name, ms->env->array);
		if (!tree->path)
			return (-1);
	}
	else
		tree->path = NULL;
	return (0);
}

int	exec_simple_expand(t_exec *tree, t_minishell *ms)
{
	if (tree->rdr_lst)
	{
		if (cmd_tree_simple_expand(tree->rdr_lst, ms) < 0)
			return (-1);
	}
	if (tree->arg_lst)
	{
		tree->exp_arg_lst = expansion_full(tree->arg_lst, ms);
		if (!(tree->exp_arg_lst))
			return (-1);
	}
	if (tree->exp_arg_lst && tree->exp_arg_lst->type == END)
		tree->args = exec_get_args(NULL);
	else
		tree->args = exec_get_args(tree->exp_arg_lst);
	if (!(tree->args))
		return (-1);
	if (exec_set_name(tree) < 0)
		return (-1);
	if (exec_set_path(tree, ms) < 0)
		return (-1);
	return (0);
}
