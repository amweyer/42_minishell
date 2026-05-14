/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   tokenize.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: cybourge <cybourge@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/09 13:48:41 by cybourge          #+#    #+#             */
/*   Updated: 2025/10/15 18:04:36 by cybourge         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

static void	tokenize_init(t_token **a, t_token **b, t_token **c, int *f)
{
	*a = NULL;
	*b = NULL;
	*c = NULL;
	*f = 0;
}

static t_token	*add_end_token(t_token **head, t_token *token)
{
	t_token	*final_token;

	final_token = token_create("", 0);
	if (!final_token)
		return (NULL);
	final_token->type = END;
	final_token->next = NULL;
	if (token)
		token->next = final_token;
	else
		*head = final_token;
	return (final_token);
}

static void	add_to_chain(t_token **head, t_token **tail, t_token *current)
{
	t_token	*iter;

	if (!(*head))
	{
		*head = current;
		*tail = current;
	}
	else
	{
		iter = *tail;
		while (iter->next != NULL)
			iter = iter->next;
		iter->next = current;
		*tail = current;
	}	
}

t_token	*tokenize(char *line, char *operators, char	*whitespace)
{
	t_token	*head;
	t_token	*current;
	t_token	*tail;
	int		i;

	tokenize_init(&head, &current, &tail, &i);
	while (line[i])
	{
		while (line[i] && is_in(line[i], whitespace))
			i++;
		if (line[i])
		{
			current = tokenize_get_token(line, &i, operators, whitespace);
			if (!current)
				return (token_chain_free(head), NULL);
			add_to_chain(&head, &tail, current);
		}
	}
	current = add_end_token(&head, current);
	if (!current)
		return (token_chain_free(head), NULL);
	return (head);
}
