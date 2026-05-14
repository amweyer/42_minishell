/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   minishell_execute.c                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: cybourge <cybourge@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/06 10:40:37 by cybourge          #+#    #+#             */
/*   Updated: 2025/11/17 17:02:48 by cybourge         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

int	minishell_execute(t_minishell *ms)
{
	signal_settings(EXEC);
	if (ms->tree->type == EXEC_CMD)
		ms->last_status = exec_execute_singleton((t_exec *) ms->tree, ms->env);
	else
		ms->last_status = cmd_tree_execute(ms->tree, ms->env);
	signal_settings(BASE);
	return (ms->last_status);
}
