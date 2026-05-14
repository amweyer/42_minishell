/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   strvect_free.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: cybourge <cybourge@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/28 09:53:14 by cybourge          #+#    #+#             */
/*   Updated: 2025/10/28 09:53:21 by cybourge         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

// Frees the strvect type, sets to NULL the pointer.
void	strvect_free(t_strvect **strvect)
{
	unsigned int	i;

	i = 0;
	while (i < (*strvect)->size)
	{
		free((*strvect)->array[i]);
		i++;
	}
	free((*strvect)->array);
	free((*strvect));
	*strvect = NULL;
}
