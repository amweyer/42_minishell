/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   token_chain_size.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: amweyer <amweyer@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/03 14:20:10 by amweyer           #+#    #+#             */
/*   Updated: 2025/11/03 16:50:06 by amweyer          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

int	token_chain_size(t_token *token)
{
	int	i;

	i = 0;
	while (token != NULL)
	{
		i++;
		token = token->next;
	}
	return (i);
}
