/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   strtab_cpy.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: cybourge <cybourge@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/28 09:55:19 by cybourge          #+#    #+#             */
/*   Updated: 2025/10/28 09:55:26 by cybourge         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

// Does surface copy of src's elements into dest 
void	strtab_cpy(char **dest, char **src, unsigned int s_len)
{
	unsigned int	i;

	i = 0;
	while (i < s_len)
	{
		dest[i] = src[i];
		i++;
	}
}
