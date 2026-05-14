/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   token_chain_add.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: cybourge <cybourge@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/15 09:36:25 by cybourge          #+#    #+#             */
/*   Updated: 2025/10/16 08:30:02 by cybourge         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

int	token_chain_add(t_token **tok_lst, t_token *token)
{
	t_token	*to_add;
	t_token	*last;

	if (*tok_lst == NULL)
	{
		to_add = token_copy(token);
		if (!to_add)
			return (-1);
		*tok_lst = to_add;
		return (0);
	}
	last = *tok_lst;
	while (last->next != NULL)
		last = last->next;
	to_add = token_copy(token);
	if (!to_add)
		return (-1);
	last->next = to_add;
	return (0);
}
