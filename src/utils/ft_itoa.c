/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_itoa.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: amweyer <amweyer@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/23 16:24:16 by cybourge          #+#    #+#             */
/*   Updated: 2025/10/19 18:34:12 by amweyer          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

static void	add_neg(char buff[11], int i, int *size, int n)
{
	if (n < 0)
	{
		buff[i] = '-';
		(*size)++;
	}
}

static void	get_number(char buff[11], int *size, int n)
{
	int				i;
	unsigned int	abs;

	*size = 0;
	i = 0;
	if (n < 0)
		abs = -n;
	else
		abs = n;
	if (abs == 0)
	{
		*size = 1;
		buff[i] = '0';
		return ;
	}
	while (abs > 0)
	{
		buff[i] = '0' + abs % 10;
		abs = abs / 10;
		i++;
		(*size)++;
	}
	add_neg(buff, i, size, n);
}

char	*ft_itoa(int n)
{
	char	num_buff[11];
	int		size;
	int		i;
	char	*number;

	ft_memset(num_buff, 0, 11);
	get_number(num_buff, &size, n);
	number = malloc(sizeof(char) * (size + 1));
	if (!number)
		return (NULL);
	number[size] = '\0';
	i = 0;
	while (i < size)
	{
		number[i] = num_buff[size - i - 1];
		i++;
	}
	return (number);
}
