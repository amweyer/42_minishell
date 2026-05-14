/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   wildcard_is_present.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: amweyer <amweyer@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/27 20:25:39 by amweyer           #+#    #+#             */
/*   Updated: 2025/10/29 11:19:19 by amweyer          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

bool	wildcard_is_present(const char *str)
{
	int		i;
	bool	in_dq;
	bool	in_sq;

	if (!str)
		return (false);
	i = 0;
	in_dq = false;
	in_sq = false;
	while (str[i])
	{
		if (str[i] == DOUBLE_QUOTE)
			in_dq = !in_dq;
		else if (str[i] == SINGLE_QUOTE)
			in_sq = !in_sq;
		else if (str[i] == '*' && !in_dq && !in_sq)
			return (true);
		i++;
	}
	return (false);
}
