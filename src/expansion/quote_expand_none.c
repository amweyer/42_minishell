/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   quote_expand_none.c                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: amweyer <amweyer@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/29 10:00:00 by amweyer           #+#    #+#             */
/*   Updated: 2025/11/13 15:22:57 by amweyer          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

char	*quote_expand_none(char *str, t_minishell *ms, int *consumed)
{
	char		*result;
	t_exp_ctx	*exp;

	exp = ctx_init(0, str, "", ms);
	if (!exp)
		return (NULL);
	if (quote_expand_variables(exp) == -1)
	{
		free(exp->result);
		ctx_free(exp);
		return (NULL);
	}
	result = exp->result;
	*consumed = exp->i;
	ctx_free(exp);
	return (result);
}
