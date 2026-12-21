/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line_utils.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yabuzaid <yabuzaid@student.42amman.com>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/22 20:32:08 by yabuzaid          #+#    #+#             */
/*   Updated: 2026/11/22 20:32:08 by yabuzaid         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"

int	find_newline(char *c)
{
	int	i;

	i = 0;
	if (!c)
		return (-1);
	while (c[i])
	{
		if (c[i] == '\n')
			return (i);
		i++;
	}
	return (-1);
}

void	copy_cont(char *src, int bytes, char *dest, int start)
{
	int	i;

	i = 0;
	while (i < bytes)
	{
		dest[start + i] = src[i];
		i++;
	}
}

int	len(char *s)
{
	int	i;

	i = 0;
	if (!s)
		return (0);
	while (s[i])
		i++;
	return (i);
}

char	*str_join(char *s, char *buffer, int bytes)
{
	char	*str;
	int		slen;

	slen = len(s);
	str = malloc(slen + bytes + 1);
	if (!str)
		return (NULL);
	if (s)
		copy_cont(s, slen, str, 0);
	copy_cont(buffer, bytes, str, slen);
	str[slen + bytes] = '\0';
	free(s);
	return (str);
}

int	read_and_store(int fd, char *buffer, char **s)
{
	int		bytes;
	char	*joined;

	bytes = read(fd, buffer, BUFFER_SIZE);
	if (bytes <= 0)
		return (bytes);
	buffer[bytes] = '\0';
	joined = str_join(*s, buffer, bytes);
	if (!joined)
		return (-1);
	*s = joined;
	return (bytes);
}
