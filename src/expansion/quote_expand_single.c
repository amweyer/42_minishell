/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   quote_expand_single.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: amweyer <amweyer@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/29 10:00:00 by amweyer           #+#    #+#             */
/*   Updated: 2025/11/19 14:47:15 by amweyer          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

char	*quote_expand_single(char *str, int *consumed)
{
	int	i;

	i = 1;
	while (str[i] && str[i] != SINGLE_QUOTE)
		i++;
	if (str[i] == SINGLE_QUOTE)
		i++;
	*consumed = i;
	return (ft_substr(str, 0, i));
}
