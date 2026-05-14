/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   minishell_init.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: cybourge <cybourge@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/06 10:37:30 by cybourge          #+#    #+#             */
/*   Updated: 2025/11/25 14:28:46 by cybourge         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

int	minishell_init(t_minishell *ms, char **env)
{
	if (ft_rand_init() < 0)
		return (-1);
	signal_settings(BASE);
	if (!isatty(0) || !isatty(1) || !isatty(2))
	{
		perror("minishell: ");
		return (-1);
	}
	using_history();
	rl_getc_function = getc;
	ms->env = strvect_create(env, array_len(env));
	if (ms->env == NULL)
	{
		err_msg("Critical Error in Initialisation\n");
		return (-1);
	}
	return (0);
}
