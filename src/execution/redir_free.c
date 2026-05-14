/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   redir_free.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: cybourge <cybourge@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/15 14:24:43 by cybourge          #+#    #+#             */
/*   Updated: 2025/11/06 13:55:26 by cybourge         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

void	redir_free(t_cmd_tree	*rdr_lst)
{
	t_redir	*iter;
	t_redir	*tmp;

	iter = (t_redir *) rdr_lst;
	while (iter != NULL)
	{
		tmp = iter->next;
		if (iter->type == HD_CMD)
		{
			if (iter->hd_fd >= 0)
				close(iter->hd_fd);
			if (iter->hd_efd >= 0)
				close(iter->hd_efd);
		}
		free(iter->filename);
		free(iter);
		iter = tmp;
	}
}
