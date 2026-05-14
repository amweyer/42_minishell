/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse_tree.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: cybourge <cybourge@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/15 14:28:11 by cybourge          #+#    #+#             */
/*   Updated: 2025/11/06 10:17:31 by cybourge         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

static t_touple	token_get_bp(const t_token *token)
{
	t_touple	bp;

	ft_memset(&bp, 0, sizeof(t_touple));
	if (token->type == OP_OR || token->type == OP_AND)
	{
		bp.lbp = 2;
		bp.rbp = 3;
		return (bp);
	}
	else if (token->type == OP_PIPE)
	{
		bp.lbp = 4;
		bp.rbp = 5;
		return (bp);
	}
	else
		write(STDERR_FILENO, "WE SHOULD'T HAVE COME HERE !\n", 29);
	return (bp);
}

static t_cmd_type	token_get_cmd_type(t_type type)
{
	if (type == OP_PIPE)
		return (PIPE_CMD);
	else if (type == OP_OR)
		return (OR_CMD);
	else if (type == OP_AND)
		return (AND_CMD);
	else
		return (INVALID_CMD);
}

static int	parse_loop(t_cmd_tree **t, t_token **tok_c, int m_bp, t_token *tok)
{
	t_touple	bp;
	t_cmd_tree	*right;

	while (true)
	{
		tok = token_chain_peek(*tok_c);
		if (tok->type == INVALID)
			return (err_syntax("Bad Token\n"), -1);
		else if (tok->type == END)
			break ;
		else if (is_valid_infix(tok))
		{
			bp = token_get_bp(tok);
			if (bp.lbp < m_bp)
				break ;
			token_chain_next(tok_c);
			right = parse_tree(tok_c, bp.rbp);
			if (!right)
				return (-1);
			*t = node_create(token_get_cmd_type(tok->type), *t, right);
			continue ;
		}
		break ;
	}
	return (0);
}

t_cmd_tree	*parse_tree(t_token **token_chain, int min_bp)
{
	t_cmd_tree	*tree;
	t_token		*token;

	token = token_chain_peek(*token_chain);
	if (token->type == OP_OPEN_PAREN)
	{
		token_chain_next(token_chain);
		tree = parse_subshell(token_chain, 0);
		if (!tree)
			return (NULL);
	}
	else if (token->type == WORD || is_redirection(token))
	{
		tree = parse_exec(token_chain);
		if (!tree)
			return (NULL);
	}
	else if (token->type == END)
		return (err_syntax("Bad Token\n"), NULL);
	else
		return (err_syntax("Bad Token\n"), NULL);
	if (parse_loop(&tree, token_chain, min_bp, token) < 0)
		return (cmd_tree_free(tree), NULL);
	return (tree);
}
