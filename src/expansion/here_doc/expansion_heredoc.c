/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   expansion_heredoc.c                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: amweyer <amweyer@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/05 11:58:28 by amweyer           #+#    #+#             */
/*   Updated: 2025/11/13 16:44:01 by amweyer          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

static char	*expand_line_hd(char *str, char *filename, t_minishell *ms)
{
	char		*ret;
	t_exp_ctx	*exp;

	if (is_in(SINGLE_QUOTE, filename) || is_in(DOUBLE_QUOTE, filename))
	{
		ret = ft_strdup(str);
		return (ret);
	}
	exp = ctx_init(0, str, "", ms);
	if (!exp)
		return (NULL);
	if (quote_expand_variables(exp) == -1)
	{
		free(exp->result);
		ctx_free(exp);
		return (NULL);
	}
	ret = exp->result;
	ctx_free(exp);
	return (ret);
}

static bool	is_delimitor(char *line, char *filename)
{
	char	*delimitor;

	if (!filename || filename[0] == '\0' || !line)
		return (true);
	if (is_in(SINGLE_QUOTE, filename) || is_in(DOUBLE_QUOTE, filename))
		delimitor = expansion_quote_removal_token(filename);
	else
		delimitor = ft_strdup(filename);
	if (line && ft_strcmp(line, delimitor) == 0)
	{
		free(delimitor);
		return (true);
	}
	free(delimitor);
	return (false);
}

static int	process_heredoc_lines(int hd_fd, int exp_write_fd, char *filename,
		t_minishell *ms)
{
	char	*line;
	char	*exp_line;

	line = get_next_line(hd_fd);
	while (line)
	{
		if (is_delimitor(line, filename))
			return (free(line), free_gnl(), 0);
		exp_line = expand_line_hd(line, filename, ms);
		if (!exp_line)
			return (free(line), free_gnl(), -1);
		write(exp_write_fd, exp_line, ft_strlen(exp_line));
		free(exp_line);
		free(line);
		line = get_next_line(hd_fd);
	}
	free(line);
	free_gnl();
	return (0);
}

int	expansion_heredoc(t_redir *rdr, t_minishell *ms)
{
	int	exp_read_fd;
	int	exp_write_fd;
	int	status;

	if (get_temp_file(&exp_read_fd, &exp_write_fd) < 0)
		return (-1);
	status = process_heredoc_lines(rdr->hd_fd, exp_write_fd, rdr->filename, ms);
	if (status < 0)
		return (-1);
	close(rdr->hd_fd);
	close(exp_write_fd);
	rdr->hd_fd = exp_read_fd;
	return (0);
}
