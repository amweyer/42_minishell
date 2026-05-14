/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   expansion_quote_removal.c                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: amweyer <amweyer@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/29 10:00:00 by amweyer           #+#    #+#             */
/*   Updated: 2025/10/30 16:16:55 by amweyer          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

bool	expansion_quote_removal(t_token *token_chain)
{
	char	*cleaned;
	char	*old_raw;

	if (!token_chain)
		return (false);
	while (token_chain)
	{
		cleaned = expansion_quote_removal_token(token_chain->raw);
		if (!cleaned)
			return (false);
		old_raw = token_chain->raw;
		token_chain->raw = ft_strdup(cleaned);
		free(old_raw);
		free(cleaned);
		if (!token_chain->raw)
			return (false);
		token_chain = token_chain->next;
	}
	return (true);
}
