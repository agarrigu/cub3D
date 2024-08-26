/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_get_next_line.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: algarrig <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/08/20 14:53:26 by algarrig          #+#    #+#             */
/*   Updated: 2024/08/22 15:04:30 by algarrig         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include "ft.h"

/**
 * TODO: there is no error checking, mainly
 * 1) `fd' must be a valid file descriptor
 * 2) read() does not return error
 * 3) `GNL_BUFF_SIZE' does not break ft_strdup()
 */
char	*ft_get_next_line(int fd)
{
	static char	buff[GNL_BUFF_SIZE + 1];
	char		*line;
	char		*nl_mark;
	ssize_t		bytes_read;

	line = ft_strdup(buff);
	while (42)
	{
		nl_mark = ft_strchr(line, '\n');
		if (nl_mark)
			break ;
		bytes_read = read(fd, buff, GNL_BUFF_SIZE);
		if (!bytes_read)
			break ;
		buff[bytes_read] = '\0';
		line = ft_strjoin_freel(line, buff);
	}
	if (0 == ft_strlen(line))
		return (free(line), NULL);
	if (nl_mark && ft_strcpy(buff, nl_mark + 1))
		*(nl_mark + 1) = '\0';
	else
		*buff = '\0';
	return (line);
}
