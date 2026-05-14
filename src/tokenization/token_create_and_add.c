/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   token_create_and_add.c                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: amweyer <amweyer@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/27 20:33:04 by amweyer           #+#    #+#             */
/*   Updated: 2025/11/26 11:49:02 by amweyer          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

bool	token_create_and_add(char *start, int length, t_token **tok_lst)
{
	t_token	*tmp;

	if (!start || !tok_lst)
		return (false);
	tmp = token_create(start, length);
	if (!tmp)
		return (false);
	if (token_chain_add(tok_lst, tmp) < 0)
		return (token_free(&tmp), false);
	token_free(&tmp);
	return (true);
}
