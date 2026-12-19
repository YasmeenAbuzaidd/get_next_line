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

int find_newline(char *c)
{
    int i;

    i = 0;
    while (c[i])
    {
        if(c[i] == '\n')
            return (i);
        i++;
    }
    return (-1);
}

void copy_cont(char *src, int bytes, char *dest, int start)
{
    int i;

    i = 0;
    while (i < bytes)
    {
        dest[start + i] = src[i];
        i++;
    }
}

char *str_join(char *s, char *buffer, int bytes)
{
    char    *str;
    int     slen;

    slen = len(s);
    str = malloc(slen + bytes + 1);
    if (!str)
        return (NULL);
    copy_cont(s, slen, str, 0);
    copy_cont(buffer, bytes, str, slen);
    str[slen + bytes] = '\0';
    free(s);
    return (str);
}

int len(char *s)
{
    int i;

    i = 0;
    if (!s)
        return (0);
    while (s[i])
        i++;
    return (i);
}

char *get_next_line(int fd)
{
    char buffer[BUFFER_SIZE + 1];
    static char *s;
    int bytes;
    char *line;

    if (fd < 0)
        return (NULL);
    bytes = read(fd, buffer, BUFFER_SIZE);
    if (bytes == -1)
        return (NULL);
    if (bytes == 0)
    {
        if (len(s) == 0)
            return (NULL);
        line = malloc(len(s) + 1);
        if (!line)
            return (NULL);
        copy_cont(s, len(s), line);
        free(s);
        return (line);
    }
    buffer[bytes] = '\0';
    s = str_join(s, buffer, bytes);
    line = malloc(bytes + 1);
    if (!line)
        return (NULL);
    if (find_newline(s) != -1)
        copy_cont(s, find_newline(s) + 1, line);
    else
        copy_cont(s, bytes, line);
    return (line);
}