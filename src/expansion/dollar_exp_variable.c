/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   dollar_exp_variable.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: amweyer <amweyer@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/13 15:44:27 by amweyer           #+#    #+#             */
/*   Updated: 2025/11/19 11:25:49 by amweyer          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

int	dollar_exp_handle_variable(t_exp_ctx *exp)
{
	if (dollar_exp_append_pending_seg(exp) == -1)
		return (-1);
	append_expansion_to_result(&exp->result, exp->str, &exp->i, exp->ms);
	if (!exp->result)
		return (-1);
	exp->start = exp->i;
	return (0);
}
