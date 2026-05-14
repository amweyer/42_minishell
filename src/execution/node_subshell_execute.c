/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   node_subshell_execute.c                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: cybourge <cybourge@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/24 12:08:39 by cybourge          #+#    #+#             */
/*   Updated: 2025/10/28 13:02:39 by cybourge         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

// ss->r = ss redir list | ss->l = ss subtree 
int	node_subshell_execute(t_node *ss, t_strvect *env)
{
	int	ret;
	int	ss_pid;

	ss_pid = fork();
	if (ss_pid < 0)
		return (perror("Subshell fork failed"), EXIT_FAILURE);
	if (ss_pid == 0)
	{
		ret = cmd_tree_execute(ss->r, env);
		if (ret != EXIT_SUCCESS)
			exit_free(NULL, NULL, ret);
		ret = cmd_tree_execute(ss->l, env);
		exit_free(NULL, NULL, ret);
	}
	if (waitpid(ss_pid, &ret, 0) < 0)
		perror("SS waitpid");
	if (WIFEXITED(ret))
		return (WEXITSTATUS(ret));
	else if (WIFSIGNALED(ret))
		return (128 + WTERMSIG(ret));
	return (EXIT_FAILURE);
}
