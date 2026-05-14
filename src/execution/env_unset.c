/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   env_unset.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: cybourge <cybourge@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/28 11:24:27 by cybourge          #+#    #+#             */
/*   Updated: 2025/11/18 17:03:43 by cybourge         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

// Deletes the variable name from the environment.  
// If name does not exist in the environment, then it just returns a success.
int	env_unset(const char *name, t_strvect *env)
{
	char	*entry;
	char	*value;

	if (!is_valid_env_name(name))
		return (0);
	value = env_get(name, env);
	if (!value)
		return (0);
	entry = get_env_entry(name, value);
	if (!entry)
		return (-1);
	strvect_rem(env, entry);
	free(entry);
	return (0);
}
