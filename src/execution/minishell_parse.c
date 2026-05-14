/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   minishell_parse.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: cybourge <cybourge@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/06 10:38:47 by cybourge          #+#    #+#             */
/*   Updated: 2025/11/17 10:06:10 by cybourge         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

int	minishell_parse(t_minishell *ms)
{
	ms->tree = cmd_tree_create(ms->tokc);
	token_chain_free(ms->tokc);
	if (g_ret_code != 0)
	{
		ms->last_status = g_ret_code;
		g_ret_code = 0;
		if (ms->tree)
			cmd_tree_free(ms->tree);
		return (ms->last_status);
	}
	if (ms->tree == NULL)
		return (2);
	return (0);
}
