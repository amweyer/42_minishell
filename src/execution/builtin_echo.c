/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   builtin_echo.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: cybourge <cybourge@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/25 10:24:12 by cybourge          #+#    #+#             */
/*   Updated: 2025/10/30 15:04:28 by cybourge         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

static int	echo_display_args(bool newline, int argc, t_exec *cmd)
{
	int	i;

	if (newline)
		i = 1;
	else
		i = 2;
	while (argc - i - 1 > 0)
	{
		if (write(STDOUT_FILENO, cmd->args[i], ft_strlen(cmd->args[i])) < 0)
			return (perror("echo: "), EXIT_FAILURE);
		if (write(STDOUT_FILENO, " ", 1) < 0)
			return (perror("echo: "), EXIT_FAILURE);
		i++;
	}
	if (write(STDOUT_FILENO, cmd->args[i], ft_strlen(cmd->args[i])) < 0)
		return (perror("echo: "), EXIT_FAILURE);
	if (newline)
	{
		if (write(STDOUT_FILENO, "\n", 1) < 0)
			return (perror("echo: "), EXIT_FAILURE);
	}
	return (EXIT_SUCCESS);
}

static bool	need_newline(char *line)
{
	if (ft_strcmp(line, "-n") == 0)
		return (false);
	return (true);
}

int	builtin_echo(t_exec *cmd)
{
	int		argc;
	bool	newline;

	argc = array_len(cmd->args);
	if (argc == 1)
	{
		if (write(STDOUT_FILENO, "\n", 1) < 0)
			return (perror("echo: "), EXIT_FAILURE);
		return (EXIT_SUCCESS);
	}
	else if (argc > 1)
	{
		newline = need_newline(cmd->args[1]);
		return (echo_display_args(newline, argc, cmd));
	}
	return (EXIT_FAILURE);
}
