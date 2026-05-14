/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ctx_init.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: amweyer <amweyer@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/13 15:08:22 by amweyer           #+#    #+#             */
/*   Updated: 2025/11/13 15:34:04 by amweyer          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

t_exp_ctx	*ctx_init(int i, char *str, char *result, t_minishell *ms)
{
	t_exp_ctx	*exp;

	exp = malloc(sizeof(t_exp_ctx));
	if (!exp)
		return (NULL);
	exp->start = i;
	exp->i = i;
	exp->result = ft_strdup(result);
	if (!exp->result)
	{
		free(exp);
		return (NULL);
	}
	exp->str = str;
	exp->ms = ms;
	return (exp);
}
