/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   err_syntax.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: cybourge <cybourge@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/15 10:38:26 by cybourge          #+#    #+#             */
/*   Updated: 2025/10/16 08:30:18 by cybourge         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

void	err_syntax(char *msg)
{
	write(STDERR_FILENO, "Syntax Error : ", 15);
	write(STDERR_FILENO, msg, ft_strlen(msg));
}
