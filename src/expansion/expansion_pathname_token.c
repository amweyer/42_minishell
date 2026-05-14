/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   expansion_pathname_token.c                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: amweyer <amweyer@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/29 10:00:00 by amweyer           #+#    #+#             */
/*   Updated: 2025/11/19 16:56:08 by amweyer          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

static int	insert_sorted_sublist(t_token *sub, t_token **new_list)
{
	t_token	*tmp;

	if (!sub || !new_list)
		return (-1);
	if (sort_token_chain(&sub) < 0)
		return (token_chain_free(sub), -1);
	tmp = sub;
	while (tmp)
	{
		if (!token_create_and_add(tmp->raw, ft_strlen(tmp->raw), new_list))
			return (token_chain_free(sub), -1);
		tmp = tmp->next;
	}
	token_chain_free(sub);
	return (0);
}

static t_token	*collect_matches_from_dir(t_token *token, int *found)
{
	DIR				*dir;
	struct dirent	*entry;
	t_token			*sub;

	if (!found)
		return (NULL);
	*found = 0;
	dir = opendir(".");
	sub = NULL;
	if (!dir)
	{
		perror("opendir");
		*found = -1;
		return (NULL);
	}
	entry = readdir(dir);
	while (entry)
	{
		if (pattern_match_entry(token, &sub, entry))
			*found = 1;
		entry = readdir(dir);
	}
	closedir(dir);
	return (sub);
}

t_token	*expansion_pathname_token(t_token *token, t_token **new_list)
{
	t_token	*sub;
	int		found;

	if (!token || !new_list)
		return (NULL);
	found = 0;
	sub = collect_matches_from_dir(token, &found);
	if (found < 0)
		return (NULL);
	if (found == 0)
	{
		if (!token_create_and_add(token->raw, ft_strlen(token->raw), new_list))
			return (NULL);
	}
	else
	{
		if (insert_sorted_sublist(sub, new_list) < 0)
			return (NULL);
	}
	return (token);
}
