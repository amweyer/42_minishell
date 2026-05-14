/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   node_pipe_execute.c                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: cybourge <cybourge@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/24 11:49:33 by cybourge          #+#    #+#             */
/*   Updated: 2025/11/18 12:11:38 by cybourge         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

static void	child_error(char *p_err_msg, int fd)
{
	perror(p_err_msg);
	close(fd);
	exit_free(NULL, NULL, EXIT_FAILURE);
}

static int	execute_pipe_left(t_node *p, int fd[2], t_strvect *env)
{
	int	pid_left;
	int	ret;

	pid_left = fork();
	if (pid_left < 0)
		return (perror("fork left"), EXIT_FAILURE);
	if (pid_left == 0)
	{
		close(fd[0]);
		if (dup2(fd[1], STDOUT_FILENO) < 0)
			child_error("dup2 left", fd[1]);
		close(fd[1]);
		ret = cmd_tree_execute(p->l, env);
		if (ret < 0)
			exit_free(NULL, NULL, EXIT_FAILURE);
		exit_free(NULL, NULL, ret);
	}
	return (pid_left);
}

static int	execute_pipe_right(t_node *p, int fd[2], t_strvect *env)
{
	int	pid_right;
	int	ret;

	pid_right = fork();
	if (pid_right < 0)
		return (perror("fork right"), EXIT_FAILURE);
	if (pid_right == 0)
	{
		close(fd[1]);
		if (dup2(fd[0], STDIN_FILENO) < 0)
			child_error("dup2 right", fd[0]);
		close(fd[0]);
		ret = cmd_tree_execute(p->r, env);
		if (ret < 0)
			exit_free(NULL, NULL, EXIT_FAILURE);
		exit_free(NULL, NULL, ret);
	}
	return (pid_right);
}

int	node_pipe_execute(t_node *p, t_strvect *env)
{
	int	fd[2];
	int	pid_left;
	int	pid_right;
	int	status;

	if (pipe(fd) < 0)
		return (perror("pipe"), EXIT_FAILURE);
	pid_left = execute_pipe_left(p, fd, env);
	if (pid_left < 0)
		return (close(fd[0]), close(fd[1]), EXIT_FAILURE);
	pid_right = execute_pipe_right(p, fd, env);
	if (pid_right < 0)
		return (close(fd[0]), close(fd[1]), waitpid(pid_left, NULL, 0), 1);
	close(fd[0]);
	close(fd[1]);
	if (waitpid(pid_left, NULL, 0) < 0)
		perror("Waitpid");
	if (waitpid(pid_right, &status, 0) < 0)
		perror("Waitpid");
	if (WIFEXITED(status))
		return (WEXITSTATUS(status));
	else if (WIFSIGNALED(status))
		return (128 + WTERMSIG(status));
	return (EXIT_FAILURE);
}
