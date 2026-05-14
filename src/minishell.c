/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   minishell.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: cybourge <cybourge@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/13 12:07:01 by amweyer           #+#    #+#             */
/*   Updated: 2025/11/17 17:57:55 by cybourge         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

volatile sig_atomic_t	g_ret_code = 0;

static void	sig_print(void)
{
	if (g_ret_code == 128 + SIGINT)
		write(STDIN_FILENO, "\n", 1);
	else if (g_ret_code == 128 + SIGQUIT)
		write(STDOUT_FILENO, "Quit (core dumped)\n", 19);
}

int	main(int argc, char **argv, char **env)
{
	char		*line;
	t_minishell	ms;
	int			ret;

	(void) argc;
	(void) argv;
	ft_memset(&ms, 0, sizeof(t_minishell));
	ret = 0;
	if (minishell_init(&ms, env) < 0)
		return (EXIT_FAILURE);
	line = ms_readline(">", &ms);
	while (line)
	{
		if (ft_strlen(line) != 0)
		{
			ret = minishell_loop(&ms, line);
			ms.last_status = ret;
			sig_print();
			g_ret_code = 0;
		}
		free(line);
		line = ms_readline(">", &ms);
	}
	strvect_free(&(ms.env));
	return (ms.last_status);
}
