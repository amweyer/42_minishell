/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   exec_get_args.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: cybourge <cybourge@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/24 10:32:41 by cybourge          #+#    #+#             */
/*   Updated: 2025/11/25 12:05:14 by cybourge         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

static int	get_lst_size(t_token *lst)
{
	int	size;

	size = 0;
	while (lst != NULL)
	{
		size++;
		lst = lst->next;
	}
	return (size);
}

static int	copy_from_lst(char **tab, t_token *lst)
{
	int	i;

	i = 0;
	while (lst != NULL)
	{
		tab[i] = ft_strdup(lst->raw);
		if (!tab[i])
			return (array_free_ele(tab, i), -1);
		i++;
		lst = lst->next;
	}
	return (0);
}

char	**exec_get_args(t_token *arg_lst)
{
	char	**args;
	int		size;

	size = get_lst_size(arg_lst);
	args = malloc(sizeof(char *) * (size + 1));
	ft_memset(args, 0, sizeof(char *) * (size + 1));
	if (!args)
		return (NULL);
	if (copy_from_lst(args, arg_lst) < 0)
		return (free(args), NULL);
	args[size] = NULL;
	return (args);
}
