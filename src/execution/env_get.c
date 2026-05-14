/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   env_get.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: cybourge <cybourge@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/28 11:22:41 by cybourge          #+#    #+#             */
/*   Updated: 2025/10/30 13:11:13 by cybourge         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

// Searchs the environment for "name=value" and returns a pointer to value
// Returns NULL if no match.
char	*env_get(const char *name, t_strvect *env)
{
	unsigned int	i;
	unsigned int	len;

	i = 0;
	len = ft_strlen(name);
	while (i < env->size)
	{
		if (ft_strncmp(name, env->array[i], len) == 0)
		{
			if (env->array[i][len] == '=')
			{
				return (&(env->array[i][len + 1]));
			}
		}
		i++;
	}
	return (NULL);
}
