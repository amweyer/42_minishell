/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   is_valid_env_name.c                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: cybourge <cybourge@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/28 11:26:42 by cybourge          #+#    #+#             */
/*   Updated: 2025/10/28 11:29:01 by cybourge         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

bool	is_valid_env_name(const char *name)
{
	unsigned int	i;

	if (name == NULL || *name == '\0')
		return (false);
	if (!is_alpha(*name) && *name != '_')
		return (false);
	if (ft_strchr(name, '=') != NULL)
		return (false);
	i = 0;
	while (name[i])
	{
		if (!is_alnum(name[i]))
			return (false);
		i++;
	}
	return (true);
}
