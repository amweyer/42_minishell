/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_split.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: cybourge <cybourge@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/23 15:33:35 by cybourge          #+#    #+#             */
/*   Updated: 2025/10/30 13:15:13 by cybourge         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

static int	count_words(char const *s1, char c)
{
	int	in_word;
	int	word_count;
	int	i;

	in_word = 0;
	i = 0;
	word_count = 0;
	while (s1[i])
	{
		if (s1[i] == c)
		{
			if (in_word)
				word_count++;
			in_word = 0;
		}
		else
			in_word = 1;
		i++;
	}
	if (in_word)
		word_count++;
	return (word_count);
}

static char	*copy_to_sep(char const *s1, char c)
{
	int		i;
	char	*copied;

	i = 0;
	while (s1[i] && s1[i] != c)
		i++;
	copied = malloc(sizeof(char) * (i + 1));
	if (!copied)
		return (NULL);
	copied[i--] = '\0';
	while (i >= 0)
	{
		copied[i] = s1[i];
		i--;
	}
	return (copied);
}

static void	*safe_exit(char **word_table, int i)
{
	while (--i >= 0)
		free(word_table[i]);
	free(word_table);
	return (NULL);
}

char	**ft_split(char const *s1, char c)
{
	int		word_count;
	int		i;
	char	**word_table;

	word_count = count_words(s1, c);
	word_table = malloc(sizeof(char *) * (word_count + 1));
	if (!word_table)
		return (NULL);
	i = 0;
	while (*s1 != '\0')
	{
		if (*s1 == c)
			s1++;
		else
		{
			word_table[i] = copy_to_sep(s1, c);
			if (!(word_table[i]))
				return (safe_exit(word_table, i));
			s1 += ft_strlen(word_table[i]);
			i++;
		}
	}
	word_table[i] = NULL;
	return (word_table);
}
