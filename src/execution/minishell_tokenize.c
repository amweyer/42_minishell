/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   minishell_tokenize.c                               :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: cybourge <cybourge@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/06 10:38:08 by cybourge          #+#    #+#             */
/*   Updated: 2025/11/06 10:38:27 by cybourge         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

int	minishell_tokenize(t_minishell *ms, char *line)
{
	ms->tokc = tokenize(line, META_OP, META_WS);
	if (ms->tokc == NULL)
	{
		err_msg("Critical Error in Tokenize\n");
		return (-1);
	}
	return (0);
}
