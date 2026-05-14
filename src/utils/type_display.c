/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   type_display.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: cybourge <cybourge@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/09 13:53:16 by cybourge          #+#    #+#             */
/*   Updated: 2025/10/09 13:53:27 by cybourge         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

void	type_display(t_type type)
{
	if (type == INVALID)
		printf("{INVALID} ");
	if (type == END)
		printf("{END} ");
	if (type == OP_PIPE)
		printf("{OP_PIPE} ");
	if (type == OP_OR)
		printf("{OP_OR} ");
	if (type == OP_AND)
		printf("{OP_AND} ");
	if (type == OP_GRT)
		printf("{OP_GRT} ");
	if (type == OP_LSR)
		printf("{OP_LSR} ");
	if (type == OP_DOUBLE_GRT)
		printf("{OP_DOUBLE_GRT} ");
	if (type == OP_DOUBLE_LSR)
		printf("{OP_DOUBLE_LSR} ");
	if (type == OP_OPEN_PAREN)
		printf("{OP_OPEN_PAREN} ");
	if (type == OP_CLOSE_PAREN)
		printf("{OP_CLOSE_PAREN} ");
	if (type == WORD)
		printf("{WORD} ");
}
