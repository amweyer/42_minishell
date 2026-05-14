/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   print_indent.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: cybourge <cybourge@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/24 14:28:01 by cybourge          #+#    #+#             */
/*   Updated: 2025/10/24 14:28:19 by cybourge         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

void	print_indent(int depth, int pipe_aff[], char *msg)
{
	int	i;

	i = 0;
	while (i < depth)
	{
		if (pipe_aff[i])
			printf("|   ");
		else
			printf("    ");
		i++;
	}
	if (msg)
		printf("%s", msg);
}
