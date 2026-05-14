/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   token_copy.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: cybourge <cybourge@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/15 09:41:53 by cybourge          #+#    #+#             */
/*   Updated: 2025/10/16 08:30:10 by cybourge         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

t_token	*token_copy(t_token *original)
{
	t_token	*cpy;

	cpy = malloc(sizeof(t_token));
	if (!cpy)
		return (NULL);
	cpy->raw = ft_strdup(original->raw);
	if (!(cpy->raw))
		return (free(cpy), NULL);
	cpy->type = original->type;
	cpy->next = NULL;
	return (cpy);
}
