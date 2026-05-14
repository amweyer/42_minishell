/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse_subshell.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: cybourge <cybourge@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/15 14:33:10 by cybourge          #+#    #+#             */
/*   Updated: 2025/10/16 08:35:20 by cybourge         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

// builds the subshell tree and the redirections if needed. 
// Stops after the closing paren or redirs
t_cmd_tree	*parse_subshell(t_token **token_chain, int min_bp)
{
	t_cmd_tree	*ss_tree;
	t_cmd_tree	*rdr_lst;
	t_cmd_tree	*subshell;
	t_token		*token;

	rdr_lst = NULL;
	ss_tree = parse_tree(token_chain, min_bp);
	if (!ss_tree)
		return (NULL);
	token = token_chain_next(token_chain);
	if (token->type != OP_CLOSE_PAREN)
		return (err_syntax("BAD Token 3\n"), cmd_tree_free(ss_tree), NULL);
	token = token_chain_peek(*token_chain);
	if (is_redirection(token))
	{
		rdr_lst = parse_redirs(token_chain);
		if (!rdr_lst)
			return (cmd_tree_free(ss_tree), NULL);
	}
	subshell = node_create(SSHELL_CMD, ss_tree, rdr_lst);
	if (!subshell)
		return (cmd_tree_free(ss_tree), cmd_tree_free(rdr_lst), NULL);
	return (subshell);
}
