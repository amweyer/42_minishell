/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   quote_expand_variables.c                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: amweyer <amweyer@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/29 10:00:00 by amweyer           #+#    #+#             */
/*   Updated: 2025/11/13 15:43:31 by amweyer          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

static bool	stop_condition(t_exp_ctx *exp)
{
	if (exp->i)
		return (exp->str[exp->i] && exp->str[exp->i] != DOUBLE_QUOTE);
	return (exp->str[exp->i] && exp->str[exp->i] != DOUBLE_QUOTE
		&& exp->str[exp->i] != SINGLE_QUOTE);
}

int	quote_expand_variables(t_exp_ctx *exp)
{
	while (stop_condition(exp))
	{
		if (exp->str[exp->i] == '$')
		{
			if (dollar_exp_process(exp) == -1)
				return (-1);
		}
		else
			exp->i++;
	}
	if (exp->i > exp->start)
		append_substr_to_result(&exp->result, exp->str, exp->start, exp->i
			- exp->start);
	return (0);
}
