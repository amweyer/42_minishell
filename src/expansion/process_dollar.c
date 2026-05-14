/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   process_dollar.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: amweyer <amweyer@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/04 20:01:05 by amweyer           #+#    #+#             */
/*   Updated: 2025/11/13 15:43:39 by amweyer          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

static int	dollar_exp_is_next_quote(t_exp_ctx *exp, char quote)
{
	if (!exp || !exp->str)
		return (0);
	if (exp->str[exp->i] == '\0')
		return (0);
	return (exp->str[exp->i + 1] && exp->str[exp->i + 1] == quote);
}

int	dollar_exp_process(t_exp_ctx *exp)
{
	if (dollar_exp_is_next_quote(exp, SINGLE_QUOTE))
		return (dollar_exp_handle_single_quote(exp));
	if (dollar_exp_is_next_quote(exp, DOUBLE_QUOTE))
	{
		if (exp->i == 0 || exp->str[exp->i - 1] != DOUBLE_QUOTE)
			return (dollar_exp_handle_double_quote(exp));
		return (dollar_exp_handle_literal(exp));
	}
	return (dollar_exp_handle_variable(exp));
}
