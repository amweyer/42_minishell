/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   exit_free.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: cybourge <cybourge@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/24 11:44:01 by cybourge          #+#    #+#             */
/*   Updated: 2025/10/28 15:26:11 by cybourge         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

void	exit_free(t_cmd_tree *tree, t_strvect *env, int code)
{
	static t_cmd_tree	*reserve = NULL;
	static t_strvect	*env_reserve = NULL;

	if (tree == NULL)
	{
		cmd_tree_free(reserve);
		strvect_free(&env_reserve);
		exit(code);
	}
	else
	{
		reserve = tree;
		env_reserve = env;
	}
}
