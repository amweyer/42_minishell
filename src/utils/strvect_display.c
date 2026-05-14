/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   strvect_display.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: cybourge <cybourge@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/28 10:01:51 by cybourge          #+#    #+#             */
/*   Updated: 2025/10/28 10:02:05 by cybourge         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

void	strvect_display(t_strvect *strvect)
{
	unsigned int	i;

	printf("SIZE: %u, CAP: %u [\n", strvect->size, strvect->capacity);
	i = 0;
	while (i < strvect->size)
	{
		printf("|%s|\n", strvect->array[i]);
		i++;
	}
	printf("]\n");
}
