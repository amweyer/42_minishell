/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cmd_tree_create.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: cybourge <cybourge@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/16 09:17:11 by cybourge          #+#    #+#             */
/*   Updated: 2025/11/06 10:16:46 by cybourge         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

t_cmd_tree	*cmd_tree_create(t_token *token_chain)
{
	t_cmd_tree	*tree;
	t_token		*iter_chain;

	iter_chain = token_chain;
	if (token_chain->type == END)
		return (NULL);
	tree = parse_tree(&iter_chain, 0);
	if (iter_chain && iter_chain->type != END && tree)
	{
		err_syntax("Unexpected token ");
		err_msg(iter_chain->raw);
		err_msg("\n");
		cmd_tree_free(tree);
		return (NULL);
	}
	else if (!tree)
		return (NULL);
	return (tree);
}
