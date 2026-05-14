/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   strvect_create.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: cybourge <cybourge@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/28 09:53:39 by cybourge          #+#    #+#             */
/*   Updated: 2025/10/28 09:54:36 by cybourge         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

// Creates a strvect type with a copy of table inside.
t_strvect	*strvect_create(char **tab, unsigned int tab_size)
{
	unsigned int	i;
	t_strvect		*strvect;

	strvect = strvect_alloc(tab_size * 2);
	if (!strvect)
		return (NULL);
	i = 0;
	while (i < tab_size)
	{
		strvect->array[i] = ft_strdup(tab[i]);
		if (strvect->array[i] == NULL)
			return (strvect_free(&strvect), NULL);
		strvect->size++;
		i++;
	}
	return (strvect);
}
