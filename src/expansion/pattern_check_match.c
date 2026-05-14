/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   pattern_check_match.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: amweyer <amweyer@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/27 20:44:26 by amweyer           #+#    #+#             */
/*   Updated: 2025/10/29 14:33:07 by amweyer          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

static bool	is_hidden(t_token *tokc)
{
	int	i;

	i = 0;
	if (!tokc)
		return (false);
	if (tokc->raw[i] == SINGLE_QUOTE)
	{
		while (tokc->raw[i] == SINGLE_QUOTE)
			i++;
	}
	else if (tokc->raw[i] == DOUBLE_QUOTE)
	{
		while (tokc->raw[i] == DOUBLE_QUOTE)
			i++;
	}
	if (tokc->raw[i] == '.')
		return (true);
	return (false);
}

static bool	entry_is_dir(const struct dirent *entry, const char *name)
{
	struct stat	st;

	if (!entry || !name)
		return (false);
	if (stat(name, &st) != 0)
		return (false);
	return (S_ISDIR(st.st_mode));
}

static char	*add_slash(const char *name)
{
	char	*s;

	s = ft_strjoin_free(ft_strdup(name), ft_strdup("/"));
	if (!s)
		return (NULL);
	return (s);
}

char	*pattern_check_match(struct dirent *entry, t_token *tokc,
		const char *pat, bool directory)
{
	if (!entry || !tokc)
		return (NULL);
	if (!is_hidden(tokc) && entry->d_name[0] == '.')
		return (NULL);
	if (directory)
	{
		if (!entry_is_dir(entry, entry->d_name))
			return (NULL);
	}
	if (wildcard_match(entry->d_name, pat))
	{
		if (directory)
			return (add_slash(entry->d_name));
		return (ft_strdup(entry->d_name));
	}
	return (NULL);
}
