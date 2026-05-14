/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   err_msg_line.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: cybourge <cybourge@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/17 12:10:29 by cybourge          #+#    #+#             */
/*   Updated: 2025/11/17 12:16:22 by cybourge         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

void	err_msg_line(char *msg1, char *msg2, char *msg3)
{
	if (msg1)
		write(STDERR_FILENO, msg1, ft_strlen(msg1));
	if (msg2)
		write(STDERR_FILENO, msg2, ft_strlen(msg2));
	if (msg3)
		write(STDERR_FILENO, msg3, ft_strlen(msg3));
}
