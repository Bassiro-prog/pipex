/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   pipex.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: bnanque <bnanque@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/01 16:25:14 by bnanque           #+#    #+#             */
/*   Updated: 2025/11/01 16:25:14 by bnanque          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/pipex.h"

static void	resolve_cmd_path(char ***pcmd, char **envp)
{
	char	**paths;
	char	*path;

	paths = get_cmd_paths(envp);
	path = find_cmd((*pcmd)[0], paths);
	if (path)
	{
		free((*pcmd)[0]);
		(*pcmd)[0] = path;
	}
	free_array(paths);
}

static void	exec_first(char **argv, int *pipefd, char **envp)
{
	int		infile;
	char	**cmd;

	infile = open(argv[1], O_RDONLY);
	if (infile < 0)
	{
		perror(argv[1]);
		exit(1);
	}
	dup2(infile, STDIN_FILENO);
	dup2(pipefd[1], STDOUT_FILENO);
	close(pipefd[0]);
	close(pipefd[1]);
	if (infile >= 0)
		close(infile);
	cmd = parse_command(argv[2]);
	resolve_cmd_path(&cmd, envp);
	run_exec(cmd, envp);
}

static	void	exec_second(char **argv, int *pipefd, char **envp)
{
	int		outfile;
	char	**cmd;

	outfile = open(argv[4], O_WRONLY | O_CREAT | O_TRUNC, 0644);
	if (outfile < 0)
	{
		perror(argv[4]);
		exit(1);
	}
	dup2(pipefd[0], STDIN_FILENO);
	dup2(outfile, STDOUT_FILENO);
	close(pipefd[1]);
	close(pipefd[0]);
	close(outfile);
	cmd = parse_command(argv[3]);
	resolve_cmd_path(&cmd, envp);
	run_exec(cmd, envp);
}

void	pipex(char **argv, char **envp)
{
	int		pipefd[2];
	pid_t	c1;
	pid_t	c2;
	int		status2;

	if (pipe(pipefd) == -1)
		error_exit("pipe");
	c1 = fork();
	if (c1 == -1)
		error_exit("fork");
	if (c1 == 0)
		exec_first(argv, pipefd, envp);
	c2 = fork();
	if (c2 == -1)
		error_exit("fork");
	if (c2 == 0)
		exec_second(argv, pipefd, envp);
	close(pipefd[0]);
	close(pipefd[1]);
	waitpid(c2, &status2, 0);
	waitpid(c1, NULL, 0);
	exit_status(status2);
}

void	exit_status(int status2)
{
	int	exit_code;

	if (WIFEXITED(status2))
	{
		exit_code = WEXITSTATUS(status2);
	}
	else
		exit_code = 1;
	exit(exit_code);
}
