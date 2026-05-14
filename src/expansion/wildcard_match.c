/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   wildcard_match.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: amweyer <amweyer@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/27 20:14:37 by amweyer           #+#    #+#             */
/*   Updated: 2025/11/19 17:36:17 by amweyer          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

typedef struct s_wc_state
{
	const char	*txt;
	const char	*pat;
	const char	*star;
	const char	*match;
	bool		in_sq;
	bool		in_dq;
	bool		star_in_sq;
	bool		star_in_dq;
}				t_wc_state;

static void	wc_init(t_wc_state *s, const char *txt, const char *pat)
{
	s->txt = txt;
	s->pat = pat;
	s->star = NULL;
	s->match = NULL;
	s->in_sq = false;
	s->in_dq = false;
	s->star_in_sq = false;
	s->star_in_dq = false;
}

static bool	wc_handle_quote(t_wc_state *s)
{
	if (*s->pat == SINGLE_QUOTE)
	{
		s->in_sq = !s->in_sq;
		s->pat++;
		return (true);
	}
	if (*s->pat == DOUBLE_QUOTE)
	{
		s->in_dq = !s->in_dq;
		s->pat++;
		return (true);
	}
	return (false);
}

static bool	wc_handle_star(t_wc_state *s)
{
	if (!s->in_sq && !s->in_dq && *s->pat == '*')
	{
		s->star = s->pat++;
		s->match = s->txt;
		s->star_in_sq = s->in_sq;
		s->star_in_dq = s->in_dq;
		return (true);
	}
	return (false);
}

static bool	core_wildcard_match(t_wc_state *s)
{
	while (*s->txt)
	{
		if (wc_handle_quote(s))
			continue ;
		if (wc_handle_star(s))
			continue ;
		if (*s->pat == *s->txt)
		{
			s->pat++;
			s->txt++;
			continue ;
		}
		if (s->star)
		{
			s->pat = s->star + 1;
			s->in_sq = s->star_in_sq;
			s->in_dq = s->star_in_dq;
			s->txt = ++s->match;
			continue ;
		}
		return (false);
	}
	while (*s->pat == '*' && !s->in_sq && !s->in_dq)
		s->pat++;
	return (*s->pat == '\0');
}

bool	wildcard_match(const char *txt, const char *pat)
{
	t_wc_state	s;

	if (!txt || !pat)
		return (false);
	wc_init(&s, txt, pat);
	return (core_wildcard_match(&s));
}
