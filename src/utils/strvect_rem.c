/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   strvect_rem.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: cybourge <cybourge@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/28 09:56:40 by cybourge          #+#    #+#             */
/*   Updated: 2025/10/28 09:56:49 by cybourge         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

// Removes the first occurence if string from strvect's array, 
// shifts all the elements after
void	strvect_rem(t_strvect *strvect, char *string)
{
	unsigned int	i;

	i = 0;
	while (i < strvect->size)
	{
		if (ft_strcmp(strvect->array[i], string) == 0)
		{
			free(strvect->array[i]);
			while (i < strvect->size)
			{
				if (i < strvect->size + 1)
					strvect->array[i] = strvect->array[i + 1];
				else
					strvect->array[i] = NULL;
				i++;
			}
			strvect->size--;
		}
		i++;
	}
}
