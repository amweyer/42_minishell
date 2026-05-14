/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   expansion_word_split.c                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: amweyer <amweyer@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/29 10:00:00 by amweyer           #+#    #+#             */
/*   Updated: 2025/10/30 16:04:24 by amweyer          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

t_token	*expansion_word_split(t_token *token_chain)
{
	t_token	*new_list;
	t_token	*result;

	new_list = NULL;
	if (!token_chain)
		return (NULL);
	while (token_chain)
	{
		result = expansion_word_split_token(token_chain, &new_list);
		if (!result)
			return (token_chain_free(new_list), NULL);
		token_chain = token_chain->next;
	}
	return (new_list);
}
