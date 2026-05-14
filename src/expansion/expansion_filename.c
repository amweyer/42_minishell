/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   expansion_filename.c                               :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: amweyer <amweyer@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/03 13:52:18 by amweyer           #+#    #+#             */
/*   Updated: 2025/11/12 18:49:20 by amweyer          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

static t_token	*string_to_token(char *str)
{
	t_token	*token;

	if (!str)
		return (NULL);
	token = token_create(str, ft_strlen(str));
	if (!token)
		return (NULL);
	return (token);
}

static char	*token_to_string(t_token *token)
{
	char	*result;

	if (!token || !token->raw)
		return (NULL);
	result = ft_strdup(token->raw);
	return (result);
}

static t_token	*apply_param_and_path(t_token *init, t_minishell *ms)
{
	t_token	*step1;
	t_token	*step2;

	step1 = expansion_parameter(init, ms);
	token_chain_free(init);
	if (!step1)
		return (NULL);
	step2 = expansion_pathname(step1);
	token_chain_free(step1);
	if (!step2)
		return (NULL);
	return (step2);
}

static char	*expansion_single_filename(char *filename, t_minishell *ms)
{
	t_token	*token_chain;
	t_token	*expanded_chain;
	char	*expanded_filename;

	if (!filename)
		return (NULL);
	token_chain = string_to_token(filename);
	if (!token_chain)
		return (NULL);
	expanded_chain = apply_param_and_path(token_chain, ms);
	if (!expanded_chain)
		return (NULL);
	if (token_chain_size(expanded_chain) > 1)
	{
		err_msg("bash: ");
		err_msg(filename);
		err_msg("ambiguous redirect\n");
		token_chain_free(expanded_chain);
		return (NULL);
	}
	if (!expansion_quote_removal(expanded_chain))
		return (token_chain_free(expanded_chain), NULL);
	expanded_filename = token_to_string(expanded_chain);
	token_chain_free(expanded_chain);
	return (expanded_filename);
}

int	expansion_filename(t_redir *rdr_lst, t_minishell *ms)
{
	t_redir	*current;
	char	*expanded_name;

	current = rdr_lst;
	while (current)
	{
		if (current->filename)
		{
			expanded_name = expansion_single_filename(current->filename, ms);
			if (!expanded_name)
				return (-1);
			free(current->filename);
			current->filename = expanded_name;
		}
		current = current->next;
	}
	return (0);
}
