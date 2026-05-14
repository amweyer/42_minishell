/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   redir_create.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: cybourge <cybourge@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/15 14:36:20 by cybourge          #+#    #+#             */
/*   Updated: 2025/10/15 14:36:27 by cybourge         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

t_cmd_tree	*redir_create(t_type type, t_token *redir_word)
{
	if (type == OP_GRT || type == OP_DOUBLE_GRT)
		return (redir_output_create(type, redir_word));
	else if (type == OP_LSR)
		return (redir_input_create(redir_word));
	else if (type == OP_DOUBLE_LSR)
		return (redir_heredoc_create(redir_word));
	return (NULL);
}
