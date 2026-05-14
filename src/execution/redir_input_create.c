/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   redir_input_create.c                               :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: cybourge <cybourge@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/15 14:38:40 by cybourge          #+#    #+#             */
/*   Updated: 2025/10/24 12:58:49 by cybourge         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

t_cmd_tree	*redir_input_create(t_token *file_token)
{
	t_redir	*rdr;

	rdr = malloc(sizeof(t_redir));
	if (!rdr)
		return (NULL);
	rdr->type = RDR_CMD;
	rdr->fd = STDIN_FILENO;
	rdr->mode = O_RDONLY;
	rdr->perm = 0;
	rdr->filename = ft_strdup(file_token->raw);
	if (!(rdr->filename))
		return (free(rdr), NULL);
	rdr->next = NULL;
	return ((t_cmd_tree *) rdr);
}
