/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.h                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yabuzaid <yabuzaid@student.42amman.com>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/22 00:28:29 by yabuzaid          #+#    #+#             */
/*   Updated: 2026/12/22 00:28:29 by yabuzaid         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef GET_NEXT_LINE_H
# define GET_NEXT_LINE_H

# ifndef BUFFER_SIZE
#  define BUFFER_SIZE 50
# endif

# include <stdlib.h>
# include <unistd.h>

char	*get_next_line(int fd);
int		find_newline(char *c);
void	copy_cont(char *src, int bytes, char *dest, int start);
int		len(char *s);
char	*str_join(char *s, char *buffer, int bytes);
int		read_and_store(int fd, char *buffer, char **s);

#endif