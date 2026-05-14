/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   minishell_expand.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: cybourge <cybourge@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/06 10:39:47 by cybourge          #+#    #+#             */
/*   Updated: 2025/11/14 10:56:35 by cybourge         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

int	minishell_expand(t_minishell *ms)
{
	if (cmd_tree_simple_expand(ms->tree, ms) < 0)
		return (1);
	return (0);
}
