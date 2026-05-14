/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   exec_free.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: amweyer <amweyer@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/15 14:25:23 by cybourge          #+#    #+#             */
/*   Updated: 2025/10/30 14:21:04 by amweyer          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

// Frees elements of the NULL terminated table
static void	array_free(char **tab)
{
	int	i;

	if (tab == NULL)
		return ;
	i = 0;
	while (tab[i] != NULL)
		free(tab[i++]);
	free(tab);
}

void	exec_free(t_cmd_tree *tree)
{
	t_exec	*exec;

	exec = (t_exec *) tree;
	token_chain_free(exec->arg_lst);
	token_chain_free(exec->exp_arg_lst);
	redir_free(exec->rdr_lst);
	array_free(exec->args);
	free(exec->path);
	free(exec->name);
	free(exec);
}
