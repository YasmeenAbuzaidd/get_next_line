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

void    copy_cont(char *c, int bytes, char *line)
{
    int i;

    i = 0;
    while (i < bytes)
    {
        line[i] = c[i];
        i++;
    }
    line[i] = '\0';
}

char *get_next_line(int fd)
{
    char buffer[BUFFER_SIZE + 1];
    int bytes;
    char *line;

    if (fd < 0)
        return (NULL);
    bytes = read(fd, buffer, BUFFER_SIZE);
    if (bytes <= 0)
        return (NULL);
    buffer[bytes] = '\0';
    line = malloc(bytes + 1);
    if (!line)
        return (NULL);
    copy_cont(buffer, bytes, line);
    return (line);
}