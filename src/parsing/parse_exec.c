/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse_exec.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: cybourge <cybourge@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/15 14:34:02 by cybourge          #+#    #+#             */
/*   Updated: 2025/10/16 08:49:25 by cybourge         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

static void	*exec_err(t_token *arg_lst, t_redir *rdr_lst)
{
	token_chain_free(arg_lst);
	redir_free((t_cmd_tree *) rdr_lst);
	return (NULL);
}

static void	exec_err_syntax(void)
{
	err_syntax("Expected WORD token\n");
}

static void	exec_init(t_token **arg_lst, t_redir **rdr_lst)
{
	*arg_lst = NULL;
	*rdr_lst = NULL;
}

// builds the exec and the redirs, will stop on the next non redir operator.
t_cmd_tree	*parse_exec(t_token **token_chain)
{
	t_token	*arg_lst;
	t_redir	*rdr_lst;
	t_token	*rdr_op;
	t_token	*rdr_file;

	exec_init(&arg_lst, &rdr_lst);
	while ((*token_chain)->type == WORD || is_redirection(*token_chain))
	{
		if ((*token_chain)->type == WORD)
		{
			if (token_chain_add(&arg_lst, *token_chain) < 0)
				return (exec_err(arg_lst, rdr_lst));
			token_chain_next(token_chain);
		}
		else
		{
			rdr_op = token_chain_next(token_chain);
			rdr_file = token_chain_next(token_chain);
			if (rdr_file->type != WORD)
				return (exec_err_syntax(), exec_err(arg_lst, rdr_lst));
			if (redir_add(&rdr_lst, rdr_op, rdr_file) < 0)
				return (exec_err(arg_lst, rdr_lst));
		}
	}
	return (exec_create(arg_lst, (t_cmd_tree *)rdr_lst));
}
