/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   expansion_word_split_token.c                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: amweyer <amweyer@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/29 10:00:00 by amweyer           #+#    #+#             */
/*   Updated: 2025/11/26 11:51:49 by amweyer          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

static bool	find_next_word_segment(const char *str, int start, int *end)
{
	bool	in_dq;
	bool	in_sq;
	int		i;

	i = start;
	in_dq = false;
	in_sq = false;
	while (is_in(str[i], META_WS))
		i++;
	if (!str[i])
		return (false);
	while (str[i])
	{
		if (str[i] == SINGLE_QUOTE && !in_dq)
			in_sq = !in_sq;
		else if (str[i] == DOUBLE_QUOTE && !in_sq)
			in_dq = !in_dq;
		else if (is_in(str[i], META_WS) && !in_dq && !in_sq)
			break ;
		i++;
	}
	*end = i;
	return (true);
}

t_token	*expansion_word_split_token(t_token *token, t_token **new_list)
{
	int	start;
	int	end;
	int	word_start;

	start = 0;
	while (find_next_word_segment(token->raw, start, &end))
	{
		word_start = start;
		while (is_in(token->raw[word_start], META_WS))
			word_start++;
		if (!token_create_and_add(&token->raw[word_start], end - word_start,
				new_list))
			return (NULL);
		start = end;
	}
	if (!*token->raw && !*new_list && !token->next)
	{
		if (!token_create_and_add_end(new_list))
			return (NULL);
		return (*new_list);
	}
	return (token);
}
