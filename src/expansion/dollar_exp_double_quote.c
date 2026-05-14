/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   dollar_exp_double_quote.c                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: amweyer <amweyer@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/13 15:43:57 by amweyer           #+#    #+#             */
/*   Updated: 2025/11/14 13:11:40 by amweyer          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

int	dollar_exp_handle_double_quote(t_exp_ctx *exp)
{
	int		consumed;
	char	*seg;

	seg = NULL;
	if (exp->i > exp->start)
		append_substr_to_result(&exp->result, exp->str, exp->start, exp->i
			- exp->start);
	seg = quote_expand_double(&exp->str[exp->i + 1], exp->ms, &consumed);
	if (!seg)
		return (-1);
	exp->result = ft_strjoin_free(exp->result, seg);
	exp->i += 1 + consumed;
	exp->start = exp->i;
	return (0);
}
