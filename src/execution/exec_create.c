/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   exec_create.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: amweyer <amweyer@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/15 14:39:30 by cybourge          #+#    #+#             */
/*   Updated: 2025/10/30 14:21:38 by amweyer          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

t_cmd_tree	*exec_create(t_token *arg_lst, t_cmd_tree *rdr_lst)
{
	t_exec	*exec;

	exec = malloc(sizeof(t_exec));
	if (!exec)
		return (NULL);
	ft_memset(exec, 0, sizeof(t_exec));
	exec->type = EXEC_CMD;
	exec->exp_arg_lst = NULL;
	exec->arg_lst = arg_lst;
	exec->rdr_lst = rdr_lst;
	return ((t_cmd_tree *) exec);
}
