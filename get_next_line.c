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
    if (!c)
        return (-1);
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

int read_and_join(int fd, char **s)
{
    char	buffer[BUFFER_SIZE + 1];
    int		bytes;

    bytes = read(fd, buffer, BUFFER_SIZE);
    if (bytes <= 0)
        return (bytes);
    buffer[bytes] = '\0';
    *s = str_join(*s, buffer, bytes);
    if (!*s)
        return (-1);
    return (bytes);
}

char *get_next_line(int fd)
{
    static char *s;
    int bytes;
    int newline;
    int remain;
    int i;
    char *line;

    i = 0;
    if (fd < 0)
    return (NULL);
    if (find_newline(s) == -1)
{
    bytes = read_and_join(fd, &s);
    while (bytes > 0 && find_newline(s) == -1)
        bytes = read_and_join(fd, &s);
    if (bytes == -1)
        return (NULL);
    if (bytes == 0 && len(s) == 0)
        return (NULL);
}
    newline = find_newline(s);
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
        remain = len(s) - (newline + 1);
    }
    else
    {
        copy_cont(s, len(s), line, 0);
        line[len(s)] = '\0';
        remain = 0;
    }
    if (newline != -1)
    {
        while (i < remain)
        {
            s[i] = s[newline + 1 + i];
            i++;
        }
        s[remain] = '\0';
    }
    else
    {
        free(s);
        s = NULL;
    }
    return (line);
}