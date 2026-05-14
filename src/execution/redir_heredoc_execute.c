/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   redir_heredoc_execute.c                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: cybourge <cybourge@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/24 13:04:44 by cybourge          #+#    #+#             */
/*   Updated: 2025/11/18 12:13:34 by cybourge         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

int	redir_heredoc_execute(t_redir *hd, t_strvect *env)
{
	if (dup2(hd->hd_fd, hd->fd) < 0)
		return (EXIT_FAILURE);
	if (hd->next != NULL)
		return (cmd_tree_execute((t_cmd_tree *)hd->next, env));
	return (EXIT_SUCCESS);
}
