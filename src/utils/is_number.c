/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   is_number.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: cybourge <cybourge@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/28 15:07:56 by cybourge          #+#    #+#             */
/*   Updated: 2025/11/17 10:20:51 by cybourge         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

bool	is_number(char *str)
{
	int		i;
	bool	has_digits;

	i = 0;
	has_digits = false;
	if (str[i] == '+' || str[i] == '-')
		i++;
	while (str[i] && is_digit(str[i]))
	{
		i++;
		has_digits = true;
	}
	if (str[i] != '\0' && !has_digits)
		return (false);
	return (true);
}
