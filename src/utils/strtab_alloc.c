/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   strtab_alloc.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: cybourge <cybourge@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/28 09:54:51 by cybourge          #+#    #+#             */
/*   Updated: 2025/10/28 10:01:07 by cybourge         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

// Extra element for NULL termination.
char	**strtab_alloc(unsigned int size)
{
	char	**strtab;

	strtab = malloc(sizeof(char *) * (size + 1));
	if (!strtab)
		return (NULL);
	ft_memset(strtab, 0, sizeof(char *) * (size + 1));
	return (strtab);
}
