/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   is_redirection.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: cybourge <cybourge@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/15 11:29:58 by cybourge          #+#    #+#             */
/*   Updated: 2025/10/16 08:31:00 by cybourge         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

bool	is_redirection(t_token *token)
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
