/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   exec_get_path.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: cybourge <cybourge@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/24 10:32:57 by cybourge          #+#    #+#             */
/*   Updated: 2025/11/17 12:02:52 by cybourge         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

static void	free_table(char **table)
{
	int	i;

	i = -1;
	while (table[++i] != NULL)
		free(table[i]);
	free(table);
}

static char	*get_path_var(char **env)
{
	char	*path_var;
	int		i;
	int		n;

	path_var = NULL;
	i = 0;
	n = ft_strlen(PATH_ENTRY);
	while (env[i] != NULL)
	{
		if (ft_strncmp(PATH_ENTRY, env[i], n) == 0)
		{
			path_var = env[i];
			break ;
		}
		i++;
	}
	return (path_var);
}

static char	*find_in_table(char **path_table, char *cmd)
{
	int		i;
	char	*temp;

	i = 0;
	while (path_table[i] != NULL)
	{
		temp = ft_conc(path_table[i], cmd);
		if (!temp)
			return (NULL);
		if (access(temp, F_OK) != -1)
			return (temp);
		i++;
		free(temp);
	}
	return (NULL);
}

static char	*get_path_from_env(char *cmd, char **env)
{
	char	*path_var;
	char	**path_table;
	char	*res;

	path_var = get_path_var(env);
	if (!path_var)
		return (NULL);
	path_table = ft_split(path_var + ft_strlen(PATH_ENTRY), ':');
	if (!path_table)
		return (NULL);
	cmd = ft_conc("/", cmd);
	if (!cmd)
		return (NULL);
	res = find_in_table(path_table, cmd);
	free(cmd);
	free_table(path_table);
	return (res);
}

char	*exec_get_path(char *command, char **env)
{
	char	*path;

	if (ft_strchr(command, '/'))
		return (ft_strdup(command));
	if (env == NULL || *env == NULL)
		return (ft_strdup(command));
	path = get_path_from_env(command, env);
	if (!path)
		return (ft_strdup(""));
	return (path);
}
