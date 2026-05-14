/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_temp_file.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: amweyer <amweyer@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/07 14:58:07 by amweyer           #+#    #+#             */
/*   Updated: 2025/11/07 17:19:02 by amweyer          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

int	get_temp_file(int *read_fd, int *write_fd)
{
	int		num;
	char	*name;
	char	*full_name;

	num = ft_rand(0);
	name = ft_itoa(num);
	if (!name)
		return (-1);
	full_name = ft_conc("/tmp/", name);
	if (!full_name)
		return (free(name), -1);
	free(name);
	*read_fd = open(full_name, O_RDONLY | O_CREAT | O_TRUNC, 0664);
	if (*read_fd < 0)
		return (free(full_name), -1);
	*write_fd = open(full_name, O_WRONLY | O_CREAT | O_TRUNC, 0664);
	if (*write_fd < 0)
		return (free(full_name), close(*read_fd));
	unlink(full_name);
	free(full_name);
	return (0);
}
