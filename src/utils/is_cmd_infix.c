/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   is_cmd_infix.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: cybourge <cybourge@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/24 14:43:11 by cybourge          #+#    #+#             */
/*   Updated: 2025/10/24 14:44:04 by cybourge         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

bool	is_cmd_infix(t_cmd_type type)
{
	if (type == OR_CMD)
		return (true);
	if (type == AND_CMD)
		return (true);
	if (type == PIPE_CMD)
		return (true);
	return (false);
}
