/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_memcpy.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: cybourge <cybourge@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/23 09:41:21 by cybourge          #+#    #+#             */
/*   Updated: 2025/10/09 11:38:22 by cybourge         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

void	*ft_memcpy(void *dst, const void *src, size_t n)
{
	char		*dst0;
	const char	*src0;
	char		*end;

	dst0 = dst;
	src0 = src;
	end = dst + n;
	if (!dst && !src)
		return (dst);
	while (dst0 != end)
		*(dst0++) = *(src0++);
	return (dst);
}
