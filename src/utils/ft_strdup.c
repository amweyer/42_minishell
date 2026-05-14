/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_strdup.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: amweyer <amweyer@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/23 14:03:52 by cybourge          #+#    #+#             */
/*   Updated: 2025/10/20 11:34:18 by amweyer          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

char	*ft_strdup(const char *s)
{
	char	*dupped;
	int		length;

	if (!s)
		return (NULL);
	length = ft_strlen(s);
	dupped = malloc(sizeof(char) * (length + 1));
	if (!dupped)
		return (NULL);
	ft_strlcpy(dupped, s, length + 1);
	return (dupped);
}
