/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   print_redir.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: cybourge <cybourge@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/24 14:29:09 by cybourge          #+#    #+#             */
/*   Updated: 2025/10/24 14:29:19 by cybourge         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

void	print_redir(t_redir *rdr)
{
	if (!rdr)
		return ;
	if (rdr->fd == STDIN_FILENO)
	{
		if (rdr->mode == 0)
			printf("<");
		if ((rdr->mode) == (O_WRONLY | O_CREAT | O_TRUNC))
			printf("<<");
	}
	if (rdr->fd == STDOUT_FILENO)
	{
		if ((rdr->mode) == (O_WRONLY | O_CREAT | O_TRUNC))
			printf(">");
		if ((rdr->mode) == (O_WRONLY | O_CREAT | O_APPEND))
			printf(">>");
	}
}
