/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   redir_execute.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: cybourge <cybourge@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/24 12:48:23 by cybourge          #+#    #+#             */
/*   Updated: 2025/11/07 12:30:29 by cybourge         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

int	redir_execute(t_redir *rdr_lst, t_strvect *env)
{
	int	file_fd;

	if (rdr_lst->mode == O_RDONLY)
		file_fd = open(rdr_lst->filename, rdr_lst->mode);
	else
		file_fd = open(rdr_lst->filename, rdr_lst->mode, rdr_lst->perm);
	if (file_fd < 0)
		return (perror(rdr_lst->filename), EXIT_FAILURE);
	if (dup2(file_fd, rdr_lst->fd) < 0)
		return (perror("Redir dup2 failed"), close(file_fd), EXIT_FAILURE);
	close(file_fd);
	if (rdr_lst->next != NULL)
		return (cmd_tree_execute((t_cmd_tree *)rdr_lst->next, env));
	return (EXIT_SUCCESS);
}
