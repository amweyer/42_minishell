/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   expansion_parameter.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: amweyer <amweyer@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/29 10:00:00 by amweyer           #+#    #+#             */
/*   Updated: 2025/10/30 16:12:13 by amweyer          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

t_token	*expansion_parameter(t_token *token_chain, t_minishell *ms)
{
	t_token	*new_list;
	t_token	*expanded_token;

	new_list = NULL;
	if (!token_chain)
		return (NULL);
	while (token_chain)
	{
		expanded_token = expansion_parameter_token(token_chain, ms);
		if (!expanded_token)
			return (token_chain_free(new_list), NULL);
		if (token_chain_add(&new_list, expanded_token) < 0)
		{
			token_free(&expanded_token);
			return (token_chain_free(new_list), NULL);
		}
		token_free(&expanded_token);
		token_chain = token_chain->next;
	}
	return (new_list);
}
