/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   strvect_add.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: cybourge <cybourge@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/28 09:56:16 by cybourge          #+#    #+#             */
/*   Updated: 2025/10/28 10:02:55 by cybourge         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

// Adds the string to strvect's array, resizes if needed
int	strvect_add(t_strvect *strvect, char *string)
{
	char			**resized;

	if (strvect->size >= strvect->capacity)
	{
		resized = strtab_alloc(strvect->capacity * 2);
		if (!resized)
			return (-1);
		strtab_cpy(resized, strvect->array, strvect->size);
		free(strvect->array);
		strvect->array = resized;
		strvect->capacity *= 2;
	}	
	strvect->array[strvect->size] = ft_strdup(string);
	if (strvect->array[strvect->size] == NULL)
		return (-1);
	strvect->size++;
	return (0);
}
