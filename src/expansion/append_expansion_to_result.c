/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   append_expansion_to_result.c                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: amweyer <amweyer@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/04 20:02:39 by amweyer           #+#    #+#             */
/*   Updated: 2025/11/04 20:03:31 by amweyer          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

void	append_expansion_to_result(char **result, char *str, int *i,
		t_minishell *ms)
{
	char	*tmp;

	tmp = get_expansion_var(&str[*i], i, ms);
	*result = ft_strjoin_free(*result, tmp);
}
