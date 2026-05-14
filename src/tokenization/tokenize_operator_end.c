/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   tokenize_operator_end.c                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: cybourge <cybourge@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/09 17:09:05 by cybourge          #+#    #+#             */
/*   Updated: 2025/10/09 17:11:53 by cybourge         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

static int	tokenize_redir_op_end(int i, char *line)
{
	if (line[i] == OP_GRT_CHAR)
	{
		if (line [i + 1] == OP_GRT_CHAR)
			return (i + 1);
		return (i);
	}
	if (line[i] == OP_LSR_CHAR)
	{
		if (line[i + 1] == OP_LSR_CHAR)
			return (i + 1);
		return (i);
	}
	return (-1);
}

static int	tokenize_others_op_end(int i, char *line)
{
	if (line[i] == OP_PIPE_CHAR)
	{
		if (line[i + 1] == OP_PIPE_CHAR)
			return (i + 1);
		return (i);
	}
	else if (line[i] == OP_AND_CHAR)
	{
		if (line[i + 1] == OP_AND_CHAR)
			return (i + 1);
		return (i);
	}
	else if (line [i] == OP_OPEN_PAREN_CHAR)
		return (i);
	else if (line[i] == OP_CLOSE_PAREN_CHAR)
		return (i);
	return (-1);
}

int	tokenize_operator_end(int i, char *line)
{
	int	value;

	value = tokenize_redir_op_end(i, line);
	if (value < 0)
		return (tokenize_others_op_end(i, line));
	return (value);
}
