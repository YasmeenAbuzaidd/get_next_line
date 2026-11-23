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

char *get_next_line(int fd)
{
    char buffer[BUFFER_SIZE + 1];
    int bytes;

    if (fd < 0)
        return (NULL);
    bytes = read(fd, buffer, BUFFER_SIZE);
    if (bytes <= 0)
        return (NULL);
    buffer[bytes] = '\0';
    copy_cont(buffer);
}