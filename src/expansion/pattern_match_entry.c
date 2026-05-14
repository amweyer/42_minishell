/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   pattern_match_entry.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: amweyer <amweyer@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/27 20:41:58 by amweyer           #+#    #+#             */
/*   Updated: 2025/11/19 17:37:21 by amweyer          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

bool	is_directory(char *str)
{
	size_t	len;

	len = ft_strlen(str);
	if (len < 2)
		return (false);
	if (str[len - 1] == '/')
		return (true);
	return (false);
}

char	*get_directory_pattern(t_token *tokc)
{
	size_t	len;
	char	*out;

	if (!tokc || !tokc->raw)
		return (NULL);
	len = ft_strlen(tokc->raw);
	if (len >= 1 && tokc->raw[len - 1] == '/')
	{
		out = malloc(len);
		if (!out)
			return (NULL);
		if (len > 1)
			ft_memcpy(out, tokc->raw, len - 1);
		out[len - 1] = '\0';
		return (out);
	}
	return (NULL);
}

char	*get_pattern(t_token *tokc, bool directory)
{
	char	*pattern;

	pattern = NULL;
	if (directory)
		pattern = get_directory_pattern(tokc);
	else
		pattern = ft_strdup(tokc->raw);
	if (!pattern)
		return (false);
	return (pattern);
}

bool	pattern_match_entry(t_token *tokc, t_token **sublist,
		struct dirent *entry)
{
	char	*pattern;
	char	*name;
	bool	directory;
	bool	result;

	if (!tokc || !tokc->raw || !entry)
		return (false);
	directory = is_directory(tokc->raw);
	pattern = get_pattern(tokc, directory);
	name = pattern_check_match(entry, tokc, pattern, directory);
	if (!name)
		return (free(pattern), false);
	result = token_create_and_add(name, ft_strlen(name), sublist);
	free(name);
	free(pattern);
	return (result);
}
