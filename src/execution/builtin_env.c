/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   builtin_env.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: cybourge <cybourge@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/28 14:46:42 by cybourge          #+#    #+#             */
/*   Updated: 2025/10/30 15:04:55 by cybourge         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

int	builtin_env(t_strvect *env)
{
	unsigned int	i;

	i = 0;
	while (i < env->size)
	{
		if (write(STDOUT_FILENO, env->array[i], ft_strlen(env->array[i])) < 0)
		{
			perror("env > write:");
			return (EXIT_FAILURE);
		}
		if (write(STDOUT_FILENO, "\n", 1) < 0)
		{
			perror("env > write:");
			return (EXIT_FAILURE);
		}
		i++;
	}
	return (EXIT_SUCCESS);
}
