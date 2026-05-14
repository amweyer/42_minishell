/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   builtin_pwd.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: amweyer <amweyer@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/28 13:05:32 by cybourge          #+#    #+#             */
/*   Updated: 2025/11/14 17:37:16 by amweyer          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

int	builtin_pwd(t_strvect *env)
{
	char	*curpath;
	bool	ok;

	ok = true;
	curpath = getcwd(NULL, 0);
	if (!curpath)
	{
		ok = false;
		curpath = env_get("PWD", env);
		if (!curpath)
		{
			perror("pwd: Cannot get current directory");
			return (EXIT_FAILURE);
		}
	}
	write(STDOUT_FILENO, curpath, ft_strlen(curpath));
	write(STDOUT_FILENO, "\n", 1);
	if (ok)
		free(curpath);
	return (EXIT_SUCCESS);
}
