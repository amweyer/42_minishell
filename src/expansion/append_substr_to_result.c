/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   append_substr_to_result.c                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: amweyer <amweyer@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/04 20:03:20 by amweyer           #+#    #+#             */
/*   Updated: 2025/11/04 20:13:30 by amweyer          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

void	append_substr_to_result(char **result, char *s, int start, int len)
{
	char	*tmp;

	if (len <= 0)
		return ;
	tmp = ft_substr(s, start, len);
	*result = ft_strjoin_free(*result, tmp);
}
