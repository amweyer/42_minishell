/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   token_chain_free.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: amweyer <amweyer@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/09 13:52:46 by cybourge          #+#    #+#             */
/*   Updated: 2025/10/09 14:12:36 by amweyer          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

void	token_chain_free(t_token *token)
{
	t_token	*iter;
	t_token	*temp;

	iter = token;
	while (iter != NULL)
	{
		temp = iter->next;
		token_free(&iter);
		iter = temp;
	}
}
