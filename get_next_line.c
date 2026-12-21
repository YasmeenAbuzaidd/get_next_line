/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yabuzaid <yabuzaid@student.42amman.com>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/22 20:32:02 by yabuzaid          #+#    #+#             */
/*   Updated: 2026/11/22 20:32:02 by yabuzaid         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"

static int	read_and_join(int fd, char **s)
{
	char	*buffer;
	int		bytes;

	buffer = malloc(BUFFER_SIZE + 1);
	if (!buffer)
		return (-1);
	bytes = 1;
	while (bytes > 0 && find_newline(*s) == -1)
	{
		bytes = read_and_store(fd, buffer, s);
		if (bytes == -1)
		{
			free(buffer);
			return (-1);
		}
	}
	free(buffer);
	return (bytes);
}

static char	*make_line(char *s, int newline, int *remain)
{
	char	*line;

	if (newline != -1)
		line = malloc(newline + 2);
	else
		line = malloc(len(s) + 1);
	if (!line)
		return (NULL);
	if (newline != -1)
	{
		copy_cont(s, newline + 1, line, 0);
		line[newline + 1] = '\0';
		*remain = len(s) - (newline + 1);
	}
	else
	{
		copy_cont(s, len(s), line, 0);
		line[len(s)] = '\0';
		*remain = 0;
	}
	return (line);
}

static void	update_leftover(char **s, int newline, int remain)
{
	int	i;

	if (newline != -1)
	{
		i = 0;
		while (i < remain)
		{
			(*s)[i] = (*s)[newline + 1 + i];
			i++;
		}
		(*s)[remain] = '\0';
	}
	else
	{
		free(*s);
		*s = NULL;
	}
}

static int	check_storage(int fd, char **s)
{
	int	bytes;

	if (find_newline(*s) != -1)
		return (1);
	bytes = read_and_join(fd, s);
	if (bytes == -1)
		return (-1);
	if (bytes == 0 && len(*s) == 0)
	{
		free(*s);
		*s = NULL;
		return (0);
	}
	return (1);
}

char	*get_next_line(int fd)
{
	static char	*s;
	int			newline;
	int			remain;
	char		*line;

	if (fd < 0)
		return (NULL);
	if (check_storage(fd, &s) <= 0)
		return (NULL);
	newline = find_newline(s);
	line = make_line(s, newline, &remain);
	if (!line)
		return (NULL);
	update_leftover(&s, newline, remain);
	return (line);
}
