/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   expansion_parameter_token.c                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: cybourge <cybourge@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/29 10:00:00 by amweyer           #+#    #+#             */
/*   Updated: 2025/10/30 13:31:49 by cybourge         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

static char	*get_segment(t_token *token, int *consumed, int i, t_minishell *ms)
{
	char	*segment;

	*consumed = 0;
	if (token->raw[i] == SINGLE_QUOTE)
		segment = quote_expand_single(&token->raw[i], consumed);
	else if (token->raw[i] == DOUBLE_QUOTE)
		segment = quote_expand_double(&token->raw[i], ms, consumed);
	else
		segment = quote_expand_none(&token->raw[i], ms, consumed);
	return (segment);
}

t_token	*expansion_parameter_token(t_token *token, t_minishell *ms)
{
	int		i;
	int		consumed;
	char	*segment;
	char	*result;
	t_token	*new_token;

	i = 0;
	consumed = 0;
	new_token = NULL;
	result = ft_strdup("");
	if (!token || !result)
		return (NULL);
	while (token->raw[i])
	{
		segment = get_segment(token, &consumed, i, ms);
		if (!segment)
			return (token_free(&new_token), free(result), NULL);
		result = ft_strjoin_free(result, segment);
		i += consumed;
	}
	new_token = token_create(result, ft_strlen(result));
	return (free(result), new_token);
}
