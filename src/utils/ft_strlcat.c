/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_strlcat.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: amweyer <amweyer@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/23 10:19:14 by cybourge          #+#    #+#             */
/*   Updated: 2025/10/20 14:49:27 by amweyer          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

size_t	ft_strlcat(char *dst, const char *src, size_t size)
{
	size_t	src_size;
	size_t	dst_size;
	size_t	j;

	dst_size = ft_strlen(dst);
	src_size = ft_strlen(src);
	j = 0;
	if (size <= dst_size)
		return (src_size + size);
	while (src[j] != '\0' && (dst_size + j) < size - 1)
	{
		dst[dst_size + j] = src[j];
		j++;
	}
	dst[dst_size + j] = '\0';
	return (src_size + dst_size);
}
