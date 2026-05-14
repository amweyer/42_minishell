/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   env_set.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: cybourge <cybourge@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/28 11:23:38 by cybourge          #+#    #+#             */
/*   Updated: 2025/10/28 11:34:37 by cybourge         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

static int	env_add(const char *name, const char *value, t_strvect *env)
{
	char	*entry;

	entry = get_env_entry(name, value);
	if (!entry)
		return (-1);
	if (strvect_add(env, entry) < 0)
		return (free(entry), -1);
	return (free(entry), 0);
}

static int	env_sub(const char *name, const char *value, t_strvect *env)
{
	char	*temp;
	char	*entry;

	entry = env_get(name, env);
	temp = entry - ft_strlen(name) - 1;
	strvect_rem(env, temp);
	entry = get_env_entry(name, value);
	if (!entry)
		return (-1);
	if (strvect_add(env, entry) < 0)
		return (free(entry), -1);
	return (free(entry), 0);
}

// Adds the string "name=value" to the env if it doesn't exist.
// if overwrite is non-zero, 
//		then it adds the string regardless of its existence.
// otherwise it does nothing and returns success.
// This function makes copies of the strings pointed to by name and value.
int	env_set(const char *name, const char *value, int overwrite, t_strvect *env)
{
	char	*entry;

	if (!is_valid_env_name(name))
		return (-1);
	entry = env_get(name, env);
	if (entry == NULL)
		return (env_add(name, value, env));
	else if (overwrite != 0)
		return (env_sub(name, value, env));
	return (0);
}
