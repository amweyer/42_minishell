/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   redir_add.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: cybourge <cybourge@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/15 14:35:37 by cybourge          #+#    #+#             */
/*   Updated: 2025/10/16 08:32:16 by cybourge         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

// returns 0 on success, -1 on errors
int	redir_add(t_redir **rdr_lst, t_token *type, t_token *file)
{
	t_redir	*last;
	t_redir	*to_add;

	if (*rdr_lst == NULL)
	{
		*rdr_lst = (t_redir *)redir_create(type->type, file);
		if (!(*rdr_lst))
			return (-1);
		return (0);
	}
	last = *rdr_lst;
	while (last->next != NULL)
		last = (t_redir *)last->next;
	to_add = (t_redir *)redir_create(type->type, file);
	if (!to_add)
		return (-1);
	last->next = to_add;
	return (0);
}
