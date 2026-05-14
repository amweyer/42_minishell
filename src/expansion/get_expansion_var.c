/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_expansion_var.c                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: amweyer <amweyer@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/04 20:04:17 by amweyer           #+#    #+#             */
/*   Updated: 2025/11/04 20:04:43 by amweyer          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

char	*get_expansion_var(char *str, int *i, t_minishell *ms)
{
	int		j;
	char	*var;
	char	*env_value;

	if (!str || str[0] != '$')
		return (NULL);
	j = 1;
	if (str[j] == '?')
	{
		*i += 2;
		return (ft_itoa(ms->last_status));
	}
	while (str[j] && (ft_isalnum(str[j]) || str[j] == '_'))
		j++;
	*i += j;
	if (j == 1)
		return (ft_strdup("$"));
	var = ft_substr(str, 1, j - 1);
	if (!var)
		return (NULL);
	env_value = ft_strdup(env_get(var, ms->env));
	free(var);
	if (!env_value)
		return (ft_strdup(""));
	return (env_value);
}
