/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   is_valid_prefix.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: amweyer <amweyer@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/13 10:43:49 by amweyer           #+#    #+#             */
/*   Updated: 2025/10/13 14:49:47 by amweyer          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

bool	is_valid_prefix(const t_token *token)
{
	if (token->type == OP_GRT)
		return (true);
	if (token->type == OP_LSR)
		return (true);
	if (token->type == OP_DOUBLE_GRT)
		return (true);
	if (token->type == OP_DOUBLE_LSR)
		return (true);
	return (false);
}
