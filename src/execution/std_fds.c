/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   std_fds.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: cybourge <cybourge@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/30 14:38:08 by cybourge          #+#    #+#             */
/*   Updated: 2025/11/04 09:12:50 by cybourge         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

static int	std_fds_save(int *stdin_fd, int *stdout_fd, int *stderr_fd)
{
	*stdin_fd = dup(STDIN_FILENO);
	if (*stdin_fd < 0)
	{
		*stdin_fd = STDIN_FILENO;
		return (-1);
	}
	*stdout_fd = dup(STDOUT_FILENO);
	if (*stdout_fd < 0)
	{
		close(*stdin_fd);
		*stdin_fd = STDIN_FILENO;
		*stdout_fd = STDOUT_FILENO;
		return (-1);
	}
	*stderr_fd = dup(STDERR_FILENO);
	if (*stderr_fd < 0)
	{
		close(*stdin_fd);
		close(*stdout_fd);
		*stdin_fd = STDIN_FILENO;
		*stdout_fd = STDOUT_FILENO;
		*stderr_fd = STDERR_FILENO;
		return (-1);
	}
	return (0);
}

static int	std_fds_restore(int *stdin_fd, int *stdout_fd, int *stderr_fd)
{
	int	ret;

	ret = 0;
	if (dup2(*stdin_fd, STDIN_FILENO) < 0)
		ret = -1;
	if (dup2(*stdout_fd, STDOUT_FILENO) < 0)
		ret = -1;
	if (dup2(*stderr_fd, STDERR_FILENO) < 0)
		ret = -1;
	close(*stdin_fd);
	close(*stdout_fd);
	close(*stderr_fd);
	*stdin_fd = STDIN_FILENO;
	*stdout_fd = STDOUT_FILENO;
	*stderr_fd = STDERR_FILENO;
	return (ret);
}

int	std_fds(t_options opt)
{
	static int	stdin_fd = STDIN_FILENO;
	static int	stdout_fd = STDOUT_FILENO;
	static int	stderr_fd = STDERR_FILENO;

	if (opt == SAVE)
		return (std_fds_save(&stdin_fd, &stdout_fd, &stderr_fd));
	if (opt == RESTORE)
		return (std_fds_restore(&stdin_fd, &stdout_fd, &stderr_fd));
	return (-1);
}
