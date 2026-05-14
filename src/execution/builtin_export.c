/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   builtin_export.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: cybourge <cybourge@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/28 13:10:53 by cybourge          #+#    #+#             */
/*   Updated: 2025/10/28 15:42:46 by cybourge         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

static int	export_err_free(char *msg, char *a, char *b)
{
	err_msg(msg);
	free(a);
	free(b);
	return (-1);
}

static int	get_name_and_value(char *arg, char **name, char **value)
{
	char	*equal_pos;

	*value = NULL;
	*name = NULL;
	equal_pos = ft_strchr(arg, '=');
	if (equal_pos)
	{
		*value = ft_strdup(equal_pos + 1);
		if (!(*value))
			return (-1);
		equal_pos[0] = '\0';
	}
	else
	{
		*value = ft_strdup("");
		if (!(*value))
			return (-1);
	}
	*name = ft_strdup(arg);
	if (!(*name))
		return (free(*value), *value = NULL, -1);
	return (0);
}

static int	export_arg(char *arg, t_strvect *env)
{
	char	*equal_pos;
	char	*name;
	char	*value;

	equal_pos = ft_strchr(arg, '=');
	if (get_name_and_value(arg, &name, &value) < 0)
		return (-1);
	if (!is_valid_env_name(name))
		return (export_err_free("export: Invalid Identifier\n", name, value));
	if (equal_pos == NULL)
	{
		if (env_set(name, "", 0, env) < 0)
			return (export_err_free("export: ENV set failed\n", name, value));
	}
	else if (equal_pos[1] == '\0')
	{
		if (env_set(name, "", 1, env) < 0)
			return (export_err_free("export: ENV set failed\n", name, value));
	}
	else
	{
		if (env_set(name, value, 1, env) < 0)
			return (export_err_free("export: ENV set failed\n", name, value));
	}
	return (free(name), free(value), 0);
}

int	builtin_export(t_exec *cmd, t_strvect *env)
{
	int		i;

	if (cmd->args[1] == NULL)
		return (EXIT_SUCCESS);
	i = 1;
	while (cmd->args[i] != NULL)
	{
		if (export_arg(cmd->args[i], env) < 0)
			return (EXIT_FAILURE);
		i++;
	}
	return (0);
}
