/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   pipex.h                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: bnanque <bnanque@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/01 17:21:06 by bnanque           #+#    #+#             */
/*   Updated: 2025/11/01 17:21:06 by bnanque          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PIPEX_H
# define PIPEX_H
# include <unistd.h>
# include <stdlib.h>
# include <sys/wait.h>
# include <fcntl.h>
# include <stdio.h>
# include <string.h>
# include <errno.h>
# include "../includes/pipex.h"
# include "../lib/libft.h"
# include <string.h>

void	child_process(char **argv, int *pipefd, char **envp);
void	parent_process(char **argv, int *pipefd, char **envp);
char	**get_cmd_paths(char **envp);
char	*find_cmd(char *cmd, char **paths);
char	**parse_command(char *arg);
void	run_exec(char **cmd, char **envp);
void	exit_status(int status2);
void	free_array(char **array);
char	**ft_split(char const *s, char c);
void	ft_putstr_fd(char *s, int fd);
size_t	ft_strlen(const char *s);
char	*ft_strjoin(char const *s1, char const *s2);
int		ft_strncmp(const char *s1, const char *s2, size_t n);
void	pipex(char **argv, char **envp);
void	error_exit(char *msg);
#endif
