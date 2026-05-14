/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_env_entry.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: cybourge <cybourge@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/28 11:25:53 by cybourge          #+#    #+#             */
/*   Updated: 2025/10/28 11:28:54 by cybourge         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

// Return the string "name=value"
char	*get_env_entry(const char *name, const char *value)
{
	size_t	name_len;
	size_t	value_len;
	char	*entry;

	name_len = ft_strlen(name);
	value_len = ft_strlen(value);
	entry = malloc(sizeof(char) * (name_len + value_len + 2));
	if (!entry)
		return (NULL);
	ft_memcpy(entry, name, name_len);
	ft_memcpy(entry + name_len, "=", 1);
	ft_memcpy(entry + name_len + 1, value, value_len);
	entry[name_len + value_len + 1] = '\0';
	return (entry);
}
