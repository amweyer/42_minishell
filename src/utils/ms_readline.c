/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ms_readline.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: cybourge <cybourge@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/14 11:30:00 by cybourge          #+#    #+#             */
/*   Updated: 2025/11/14 16:40:01 by cybourge         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

char	*ms_readline(char *prompt, t_minishell *ms)
{
	char	*line;

	line = readline(prompt);
	while (g_ret_code == 128 + SIGINT)
	{
		free(line);
		rl_pending_input = '\n';
		line = readline(NULL);
		free(line);
		ms->last_status = g_ret_code;
		g_ret_code = 0;
		line = ms_readline(prompt, ms);
	}
	return (line);
}
