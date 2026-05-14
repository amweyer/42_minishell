/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   sort_token_chain.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: amweyer <amweyer@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/19 11:08:15 by amweyer           #+#    #+#             */
/*   Updated: 2025/11/19 11:22:29 by amweyer          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

int	ft_tolower(int c)
{
	if (c >= 'A' && c <= 'Z')
		return (c + 32);
	return (c);
}

int	ms_strcmp(const char *str1, const char *str2)
{
	while (*str1 && (ft_tolower(*str1) == ft_tolower(*str2)))
	{
		str1++;
		str2++;
	}
	return ((unsigned char)ft_tolower(*str1)
		- (unsigned char)ft_tolower(*str2));
}

void	sort(t_token **next, t_token **current, t_token **sorted,
		t_token **iter)
{
	(*next) = (*current)->next;
	if (!(*sorted) || ms_strcmp((*current)->raw, (*sorted)->raw) < 0)
	{
		(*current)->next = (*sorted);
		(*sorted) = (*current);
	}
	else
	{
		(*iter) = (*sorted);
		while ((*iter)->next && ms_strcmp((*iter)->next->raw,
				(*current)->raw) < 0)
			(*iter) = (*iter)->next;
		(*current)->next = (*iter)->next;
		(*iter)->next = (*current);
	}
	(*current) = (*next);
}

int	sort_token_chain(t_token **token_chain)
{
	t_token	*sorted;
	t_token	*current;
	t_token	*next;
	t_token	*iter;

	if (!token_chain)
		return (-1);
	if (!*token_chain || !(*token_chain)->next)
		return (1);
	sorted = NULL;
	current = *token_chain;
	while (current)
	{
		sort(&next, &current, &sorted, &iter);
	}
	*token_chain = sorted;
	return (1);
}
