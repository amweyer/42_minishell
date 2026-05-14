/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_substring.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: amweyer <amweyer@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/09 13:55:04 by cybourge          #+#    #+#             */
/*   Updated: 2025/10/20 11:34:10 by amweyer          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

char	*get_substring(char *string, int length)
{
	char	*sstring;

	sstring = malloc(sizeof(char) * (length + 1));
	if (!sstring)
		return (NULL);
	ft_memcpy(sstring, string, length);
	sstring[length] = '\0';
	return (sstring);
}
