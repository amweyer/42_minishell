/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   redir_heredoc_create.c                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: cybourge <cybourge@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/15 14:37:14 by cybourge          #+#    #+#             */
/*   Updated: 2025/11/14 16:36:46 by cybourge         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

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

static char	*hd_readline(char *prompt)
{
	char	*line;

	line = readline(prompt);
	if (g_ret_code == 128 + SIGINT)
	{
		free(line);
		return (NULL);
	}
	else
		return (line);
}

static int	hd_input(t_redir *rdr)
{
	int		write_fd;
	int		read_fd;
	char	*line;

	if (get_temp_file(&read_fd, &write_fd) < 0)
		return (-1);
	line = hd_readline("heredoc>");
	while (line)
	{
		if (is_delimitor(line, rdr->filename))
		{
			free(line);
			break ;
		}
		write(write_fd, line, ft_strlen(line));
		write(write_fd, "\n", 1);
		free(line);
		line = hd_readline("heredoc>");
	}
	close(write_fd);
	rdr->hd_fd = read_fd;
	if (g_ret_code != 0)
		return (-1);
	return (0);
}

t_cmd_tree	*redir_heredoc_create(t_token *delimiter)
{
	t_redir	*rdr;

	rdr = malloc(sizeof(t_redir));
	if (!rdr)
		return (NULL);
	ft_memset(rdr, 0, sizeof(t_redir));
	rdr->type = HD_CMD;
	rdr->fd = STDIN_FILENO;
	rdr->mode = O_WRONLY | O_CREAT | O_TRUNC;
	rdr->perm = 0664;
	rdr->filename = ft_strdup(delimiter->raw);
	if (!(rdr->filename))
		return (free(rdr), NULL);
	rdr->next = NULL;
	rdr->hd_efd = -1;
	rdr->hd_fd = -1;
	if (hd_input(rdr) < 0)
		return (redir_free((t_cmd_tree *)rdr), NULL);
	return ((t_cmd_tree *)rdr);
}
