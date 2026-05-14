/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   signal_settings.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: cybourge <cybourge@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/06 10:35:20 by cybourge          #+#    #+#             */
/*   Updated: 2025/11/17 17:55:39 by cybourge         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

static void	sigint_handler1(int sig)
{
	g_ret_code = 128 + sig;
}

static void	sigquit_handler(int sig)
{
	g_ret_code = 128 + sig;
}

void	signal_settings(t_signal_setting mode)
{
	if (mode == BASE)
	{
		signal(SIGINT, sigint_handler1);
		signal(SIGQUIT, SIG_IGN);
	}
	else if (mode == EXEC)
	{
		signal(SIGINT, sigint_handler1);
		signal(SIGQUIT, sigquit_handler);
	}
}
