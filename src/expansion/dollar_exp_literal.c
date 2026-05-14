/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   dollar_exp_literal.c                               :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: amweyer <amweyer@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/13 15:44:04 by amweyer           #+#    #+#             */
/*   Updated: 2025/11/19 11:25:34 by amweyer          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

int	dollar_exp_handle_literal(t_exp_ctx *exp)
{
	if (dollar_exp_append_pending_seg(exp) == -1)
		return (-1);
	exp->result = ft_strjoin_free(exp->result, ft_strdup("$"));
	if (!exp->result)
		return (-1);
	exp->i++;
	exp->start = exp->i;
	return (0);
}
