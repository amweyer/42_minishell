/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_rand.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: cybourge <cybourge@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/24 16:12:53 by cybourge          #+#    #+#             */
/*   Updated: 2025/11/04 15:54:19 by cybourge         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

unsigned int	ft_rand(int seed)
{
	static int	x = 0;

	if (seed != 0)
		x = seed;
	else
	{
		x ^= (x << 13);
		x ^= (x >> 17);
		x ^= (x << 5);
	}
	return ((unsigned int) x);
}

int	ft_rand_init(void)
{
	int	seed;

	seed = fork();
	if (seed < 0)
		return (-1);
	if (seed == 0)
		exit(EXIT_SUCCESS);
	ft_rand(seed);
	return (0);
}
