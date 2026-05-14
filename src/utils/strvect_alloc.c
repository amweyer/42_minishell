/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   strvect_alloc.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: cybourge <cybourge@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/28 09:51:48 by cybourge          #+#    #+#             */
/*   Updated: 2025/10/28 09:51:54 by cybourge         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

// Allocates a strvect type, the strvect array is NULL terminated.
t_strvect	*strvect_alloc(unsigned int total_size)
{
	t_strvect	*strvect;

	strvect = malloc(sizeof(t_strvect));
	if (!strvect)
		return (NULL);
	ft_memset(strvect, 0, sizeof(t_strvect));
	strvect->array = malloc(sizeof(char *) * (total_size + 1));
	if (!(strvect->array))
		return (free(strvect), NULL);
	ft_memset(strvect->array, 0, sizeof(char *) * (total_size + 1));
	strvect->size = 0;
	strvect->capacity = total_size;
	return (strvect);
}
