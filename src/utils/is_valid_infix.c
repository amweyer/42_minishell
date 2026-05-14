/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   is_valid_infix.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: cybourge <cybourge@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/15 10:42:07 by cybourge          #+#    #+#             */
/*   Updated: 2025/10/16 08:30:27 by cybourge         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

bool	is_valid_infix(const t_token *token)
{
	if (token->type == OP_PIPE)
		return (true);
	else if (token->type == OP_OR)
		return (true);
	else if (token->type == OP_AND)
		return (true);
	return (false);
}
