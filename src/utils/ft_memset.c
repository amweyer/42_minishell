/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_memset.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: cybourge <cybourge@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/23 09:20:10 by cybourge          #+#    #+#             */
/*   Updated: 2025/10/09 11:38:26 by cybourge         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

void	*ft_memset(void *s, int c, size_t n)
{
	char	byte;
	char	*addr;
	size_t	i;

	addr = s;
	byte = c;
	i = 0;
	while (i < n)
	{
		addr[i] = byte;
		i++;
	}
	return (s);
}
