/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   redir_output_create.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: cybourge <cybourge@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/15 14:38:03 by cybourge          #+#    #+#             */
/*   Updated: 2025/10/16 08:32:33 by cybourge         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

t_cmd_tree	*redir_output_create(t_type type, t_token *file_token)
{
	t_redir	*rdr;

	rdr = malloc(sizeof(t_redir));
	if (!rdr)
		return (NULL);
	rdr->type = RDR_CMD;
	rdr->fd = STDOUT_FILENO;
	if (type == OP_GRT)
		rdr->mode = O_WRONLY | O_CREAT | O_TRUNC;
	else if (type == OP_DOUBLE_GRT)
		rdr->mode = O_WRONLY | O_CREAT | O_APPEND;
	else
		return (free(rdr), NULL);
	rdr->perm = 0664;
	rdr->filename = ft_strdup(file_token->raw);
	if (!(rdr->filename))
		return (free(rdr), NULL);
	rdr->next = NULL;
	return ((t_cmd_tree *) rdr);
}
