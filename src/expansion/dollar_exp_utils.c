/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   dollar_exp_utils.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: amweyer <amweyer@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/13 15:44:20 by amweyer           #+#    #+#             */
/*   Updated: 2025/11/19 11:25:43 by amweyer          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

int	dollar_exp_append_pending_seg(t_exp_ctx *exp)
{
	if (!exp)
		return (-1);
	if (exp->i > exp->start)
		append_substr_to_result(&exp->result, exp->str, exp->start, exp->i
			- exp->start);
	if (!exp->result)
		return (-1);
	return (0);
}
