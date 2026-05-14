/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   token_chain_display.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: amweyer <amweyer@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/09 13:53:45 by cybourge          #+#    #+#             */
/*   Updated: 2025/10/13 14:33:41 by amweyer          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

void	token_chain_display(t_token *token)
{
	t_token	*iter;

	iter = token;
	while (iter)
	{
		token_display(iter);
		iter = iter->next;
	}
}
