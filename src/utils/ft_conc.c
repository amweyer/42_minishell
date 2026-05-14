/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_conc.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: cybourge <cybourge@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/24 10:54:43 by cybourge          #+#    #+#             */
/*   Updated: 2025/10/24 14:20:03 by cybourge         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

char	*ft_conc(char *a, char *b)
{
	ssize_t	a_len;
	ssize_t	b_len;
	char	*conc;

	a_len = 0;
	b_len = 0;
	while (a[a_len++])
		;
	while (b[b_len++])
		;
	conc = malloc(sizeof(char) * (a_len + b_len + 1));
	if (!conc)
		return (NULL);
	a_len = -1;
	b_len = -1;
	while (a[++a_len])
		conc[a_len] = a[a_len];
	while (b[++b_len])
		conc[a_len + b_len] = b[b_len];
	conc[a_len + b_len] = '\0';
	return (conc);
}
