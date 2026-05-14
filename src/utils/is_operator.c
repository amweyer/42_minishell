/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   is_operator.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: amweyer <amweyer@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/13 10:28:28 by amweyer           #+#    #+#             */
/*   Updated: 2025/10/13 14:49:36 by amweyer          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

bool	is_operator(const t_token *token)
{
	if (token->type == OP_PIPE)
		return (true);
	if (token->type == OP_OR)
		return (true);
	if (token->type == OP_AND)
		return (true);
	if (token->type == OP_GRT)
		return (true);
	if (token->type == OP_LSR)
		return (true);
	if (token->type == OP_DOUBLE_GRT)
		return (true);
	if (token->type == OP_DOUBLE_LSR)
		return (true);
	if (token->type == OP_OPEN_PAREN)
		return (true);
	if (token->type == OP_CLOSE_PAREN)
		return (true);
	return (false);
}
