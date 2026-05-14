/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   token_get_type.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: amweyer <amweyer@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/09 13:57:22 by cybourge          #+#    #+#             */
/*   Updated: 2025/10/09 14:13:33 by amweyer          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

t_type	token_get_type(t_token *token)
{
	if (!(token->raw))
		return (INVALID);
	if (!ft_strcmp(token->raw, ""))
		return (END);
	if (!ft_strcmp(token->raw, OP_PIPE_STR))
		return (OP_PIPE);
	if (!ft_strcmp(token->raw, OP_OR_STR))
		return (OP_OR);
	if (!ft_strcmp(token->raw, OP_AND_STR))
		return (OP_AND);
	if (!ft_strcmp(token->raw, OP_GRT_STR))
		return (OP_GRT);
	if (!ft_strcmp(token->raw, OP_LSR_STR))
		return (OP_LSR);
	if (!ft_strcmp(token->raw, OP_DOUBLE_GRT_STR))
		return (OP_DOUBLE_GRT);
	if (!ft_strcmp(token->raw, OP_DOUBLE_LSR_STR))
		return (OP_DOUBLE_LSR);
	if (!ft_strcmp(token->raw, OP_OPEN_PAREN_STR))
		return (OP_OPEN_PAREN);
	if (!ft_strcmp(token->raw, OP_CLOSE_PAREN_STR))
		return (OP_CLOSE_PAREN);
	return (WORD);
}
