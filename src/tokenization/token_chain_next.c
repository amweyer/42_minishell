/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   token_chain_next.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: amweyer <amweyer@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/13 11:27:57 by amweyer           #+#    #+#             */
/*   Updated: 2025/10/13 13:22:01 by amweyer          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

t_token	*token_chain_next(t_token **token_chain)
{
	t_token	*current_token;

	current_token = NULL;
	if (*token_chain == NULL)
		return (NULL);
	current_token = *token_chain;
	*token_chain = (*token_chain)->next;
	return (current_token);
}
