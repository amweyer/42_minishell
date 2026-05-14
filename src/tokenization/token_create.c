/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   token_create.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: amweyer <amweyer@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/09 13:52:19 by cybourge          #+#    #+#             */
/*   Updated: 2025/10/09 14:13:42 by amweyer          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

t_token	*token_create(char *start, int length)
{
	t_token	*token;

	token = malloc(sizeof(t_token));
	if (!token)
		return (NULL);
	ft_memset(token, 0, sizeof(token));
	token->raw = get_substring(start, length);
	if (!token->raw)
		return (token_free(&token), NULL);
	token->type = token_get_type(token);
	token->next = NULL;
	return (token);
}
