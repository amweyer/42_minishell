/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   expansion_pathname.c                               :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: amweyer <amweyer@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/29 10:00:00 by amweyer           #+#    #+#             */
/*   Updated: 2025/11/19 16:17:16 by amweyer          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

t_token	*expansion_pathname(t_token *token_chain)
{
	t_token	*new_list;

	if (!token_chain)
		return (NULL);
	new_list = NULL;
	while (token_chain)
	{
		if (wildcard_is_present(token_chain->raw))
		{
			if (!expansion_pathname_token(token_chain, &new_list))
				return (token_chain_free(new_list), NULL);
		}
		else
		{
			if ((token_chain_add(&new_list, token_chain)) < 0)
				return (token_chain_free(new_list), NULL);
		}
		token_chain = token_chain->next;
	}
	return (new_list);
}
