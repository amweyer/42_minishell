/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_substr.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: amweyer <amweyer@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/23 14:15:06 by cybourge          #+#    #+#             */
/*   Updated: 2025/10/20 10:57:12 by amweyer          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

char	*ft_substr(char const *s, unsigned int start, size_t len)
{
	char	*substr;
	size_t	sub_length;
	size_t	s_length;

	if (!s)
		return (NULL);
	s_length = ft_strlen(s);
	if (start + len < s_length)
		sub_length = len;
	else if (start > s_length)
		sub_length = 0;
	else
		sub_length = s_length - start;
	substr = malloc(sizeof(char) * (sub_length + 1));
	if (!substr)
		return (NULL);
	if (start < s_length)
		ft_strlcpy(substr, s + start, sub_length + 1);
	substr[sub_length] = '\0';
	return (substr);
}
