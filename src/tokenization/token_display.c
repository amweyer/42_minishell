/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   token_display.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: amweyer <amweyer@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/13 13:26:29 by amweyer           #+#    #+#             */
/*   Updated: 2025/10/13 14:49:52 by amweyer          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

void	token_display(t_token *token)
{
	if (!token)
		return ;
	printf("TYPE:");
	type_display(token->type);
	printf("  ");
	printf("VALUE : {%s}\n", token->raw);
}
