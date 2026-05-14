/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   token_free.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: amweyer <amweyer@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/09 13:51:36 by cybourge          #+#    #+#             */
/*   Updated: 2025/10/27 20:48:46 by amweyer          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

void	token_free(t_token **tok)
{
	if (!tok || !*tok)
		return ;
	if ((*tok)->raw)
		free((*tok)->raw);
	free(*(tok));
	*tok = NULL;
}
