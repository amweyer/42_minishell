/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   minishell_loop.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: cybourge <cybourge@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/06 10:41:20 by cybourge          #+#    #+#             */
/*   Updated: 2025/11/19 10:28:32 by cybourge         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

int	minishell_loop(t_minishell *ms, char *line)
{
	int	ret;

	if (is_ws_line(line))
		return (0);
	if (line && ft_strlen(line) > 0)
		add_history(line);
	ret = minishell_tokenize(ms, line);
	if (ret != 0)
		return (2);
	ret = minishell_parse(ms);
	if (ret != 0)
		return (ret);
	exit_free(ms->tree, ms->env, 0);
	ret = minishell_expand(ms);
	if (ret != 0)
		return (cmd_tree_free(ms->tree), ret);
	ret = minishell_execute(ms);
	return (cmd_tree_free(ms->tree), ret);
}
