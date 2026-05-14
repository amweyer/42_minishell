/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   expansion_quote_removal_token.c                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: amweyer <amweyer@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/29 10:00:00 by amweyer           #+#    #+#             */
/*   Updated: 2025/11/13 18:23:36 by amweyer          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

static int	handle_quotes(const char *str, int i, char *result, int *j)
{
	char	q;

	q = str[i];
	i++;
	while (str[i] && str[i] != q)
		result[(*j)++] = str[i++];
	if (str[i] == q)
		i++;
	return (i);
}

char	*expansion_quote_removal_token(const char *str)
{
	char	*result;
	int		i;
	int		j;

	if (!str)
		return (NULL);
	result = malloc(ft_strlen(str) + 1);
	if (!result)
		return (NULL);
	i = 0;
	j = 0;
	while (str[i])
	{
		if (str[i] == '$'
			&& (str[i + 1] == DOUBLE_QUOTE || str[i + 1] == SINGLE_QUOTE)
			&& (i == 0 || str[i - 1] != '$'))
			i = handle_quotes(str, i + 1, result, &j);
		else if (str[i] == DOUBLE_QUOTE || str[i] == SINGLE_QUOTE)
			i = handle_quotes(str, i, result, &j);
		else
			result[j++] = str[i++];
	}
	result[j] = '\0';
	return (result);
}
