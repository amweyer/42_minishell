/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   token_create_and_add_end.c                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: amweyer <amweyer@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/26 11:43:24 by amweyer           #+#    #+#             */
/*   Updated: 2025/11/26 11:49:07 by amweyer          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

static t_token	*create_end_token(void)
{
	t_token	*final_token;

	final_token = token_create("", 0);
	if (!final_token)
		return (NULL);
	final_token->type = END;
	final_token->next = NULL;
	return (final_token);
}

bool	token_create_and_add_end(t_token **tok_lst)
{
	t_token	*tmp;

	if (!tok_lst)
		return (false);
	tmp = create_end_token();
	if (!tmp)
		(false);
	if (token_chain_add(tok_lst, tmp) < 0)
		return (token_free(&tmp), false);
	token_free(&tmp);
	return (true);
}
