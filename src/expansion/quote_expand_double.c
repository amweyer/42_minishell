/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   quote_expand_double.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: amweyer <amweyer@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/29 10:00:00 by amweyer           #+#    #+#             */
/*   Updated: 2025/11/13 15:21:46 by amweyer          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

char	*quote_expand_double(char *str, t_minishell *ms, int *consumed)
{
	char		*result;
	t_exp_ctx	*exp;

	exp = ctx_init(1, str, "\"", ms);
	if (!exp)
		return (NULL);
	if (quote_expand_variables(exp) == -1)
	{
		free(exp->result);
		ctx_free(exp);
		return (NULL);
	}
	if (str[exp->i] == DOUBLE_QUOTE)
	{
		exp->result = ft_strjoin_free(exp->result, ft_strdup("\""));
		exp->i++;
	}
	result = exp->result;
	*consumed = exp->i;
	ctx_free(exp);
	return (result);
}

// char	*quote_expand_double(char *str, t_minishell *ms, int *consumed)
// {
// 	char *result;
// 	int i;

// 	result = ft_strdup("\"");
// 	if (!result)
// 		return (NULL);
// 	i = 1;
// 	i = quote_expand_variables(str, ms, i, &result);
// 	if (str[i] == DOUBLE_QUOTE)
// 	{
// 		result = ft_strjoin_free(result, ft_strdup("\""));
// 		i++;
// 	}
// 	*consumed = i;
// 	return (result);
// }