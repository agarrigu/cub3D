/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   file_parser.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: algarrig <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/08/20 12:25:08 by algarrig          #+#    #+#             */
/*   Updated: 2024/08/20 17:53:15 by algarrig         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <fcntl.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <stdbool.h>
#include "ft.h"
#include "file_parser_util.h"
#include "internal_types.h"

static int	tf_parse_map(int fd, t_map *map)
{
	return (0);
}

static int	tf_parse_config(int fd, t_config *config)
{
	const char	*line;
	const char	*it;

	while (42)
	{
		line = ft_get_next_line(fd);
		if (!line)
			break ;
		it = line;
		while (ft_isspace(*it))
			++it;
		if (-1 == ft_extract_config(config, it))
			return (free((void *)line), -1);
	}
	free((void *)line);
	return (0);
}

int	ft_parse_file(const char *path, t_map *map, t_config *config)
{
	int		fd;
	int		ret;

	ret = 0;
	fd = open(path, O_RDONLY);
	if (-1 == fd)
		return (perror("Error\nWhile trying to open .cub file"), -1);
	ft_bzero(config, sizeof(*config));
	if (-1 == tf_parse_config(fd, config))
	{
		ft_putstr_fd("Error\nWhile trying to parse .cub file's config.", 2);
		ret = -1;
	}
	if (-1 == tf_parse_map(fd, map))
	{
		ft_putstr_fd("Error\nWhile trying to parse .cub file's map.", 2);
		ret = -1;
	}
	close(fd);
	return (ret);
}
