/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   tokenize_get_token.c                               :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: amweyer <amweyer@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/09 17:07:41 by cybourge          #+#    #+#             */
/*   Updated: 2025/11/04 20:12:47 by amweyer          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

static int	match_quote(char *line, int *i, char quote)
{
	(*i)++;
	while (line[*i] && line[*i] != quote)
		(*i)++;
	if (line[*i] == quote)
	{
		(*i)++;
		return (1);
	}
	return (0);
}

static bool	is_not_ampersant(char *line, int i)
{
	if (line[i] == OP_AND_CHAR && line[i + 1] != OP_AND_CHAR)
		return (false);
	return (true);
}

static int	find_token_end(int i, char *line, char *operators, char *whitespace)
{
	if (is_in(line[i], operators) && is_not_ampersant(line, i))
		return (tokenize_operator_end(i, line));
	while (line[i])
	{
		if ((is_in(line[i], operators) && is_not_ampersant(line, i))
			|| is_in(line[i], whitespace))
			return (i - 1);
		if (line[i] == SINGLE_QUOTE)
		{
			if (!match_quote(line, &i, SINGLE_QUOTE))
				return (-1);
		}
		else if (line[i] == DOUBLE_QUOTE)
		{
			if (!match_quote(line, &i, DOUBLE_QUOTE))
				return (-1);
		}
		else
			i++;
	}
	return (i - 1);
}

t_token	*tokenize_get_token(char *line, int *i, char *ops, char *wsp)
{
	int		token_start;
	int		token_end;
	t_token	*token;

	token_start = *i;
	token_end = find_token_end(token_start, line, ops, wsp);
	if (token_end < 0)
		return (NULL);
	token = token_create(line + token_start, token_end - token_start + 1);
	if (!token)
		return (NULL);
	(*i) += (token_end - token_start) + 1;
	return (token);
}
