/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse_redirs.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: cybourge <cybourge@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/15 14:34:45 by cybourge          #+#    #+#             */
/*   Updated: 2025/10/16 08:44:48 by cybourge         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

static void	*redir_err(t_redir *rdr_lst)
{
	redir_free((t_cmd_tree *)rdr_lst);
	return (NULL);
}

static void	redir_err_syntax(void)
{
	err_syntax("Expected WORD token\n");
}

t_cmd_tree	*parse_redirs(t_token	**token_chain)
{
	t_token	*redir_type;
	t_token	*redir_file;
	t_redir	*rdr_lst;

	rdr_lst = NULL;
	while (is_redirection(*token_chain))
	{
		redir_type = token_chain_next(token_chain);
		redir_file = token_chain_next(token_chain);
		if (redir_file->type != WORD)
			return (redir_err_syntax(), redir_err(rdr_lst));
		if (redir_add(&rdr_lst, redir_type, redir_file) < 0)
			return (redir_err(rdr_lst));
	}
	return ((t_cmd_tree *) rdr_lst);
}
