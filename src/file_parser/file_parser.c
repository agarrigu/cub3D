/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   file_parser.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: algarrig <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/08/20 12:25:08 by algarrig          #+#    #+#             */
/*   Updated: 2024/08/22 17:28:19 by algarrig         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <fcntl.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <stdbool.h>
#include "../internal_types.h"
#include "../ft.h"
#include "file_parser_util.h"

static int	tf_parse_map(int fd, t_map *map)
{
	(void) fd;
	(void) map;
	return (0);
}

static int	tf_parse_config(int fd, t_config *config)
{
	const char	*line;
	const char	*it;
	int			required_settings;

	line = NULL;
	required_settings = 6;
	while (required_settings)
	{
		line = ft_get_next_line(fd);
		if (!line)
			break ;
		it = line;
		while (ft_isspace(*it))
			++it;
		if (ft_isgraph(*it) && required_settings--
			&& -1 == ft_extract_config(config, it) && required_settings++)
			break ;
		free((void *)line);
		line = NULL;
	}
	free((void *)line);
	if (required_settings != 0)
		return (-1);
	return (0);
}

int	ft_parse_file(const char *path, t_map *map, t_config *config)
{
	int		fd;
	int		ret;

	ret = 0;
	fd = open(path, O_RDONLY);
	if (-1 == fd)
		return (perror("Error\nWhile trying to open .cub file\n"), -1);
	ft_bzero(config, sizeof(*config));
	if (-1 == tf_parse_config(fd, config))
	{
		ft_putstr_fd("Error\nWhile trying to parse .cub file's config.\n", 2);
		ret = -1;
	}
	if (-1 == tf_parse_map(fd, map))
	{
		ft_putstr_fd("Error\nWhile trying to parse .cub file's map.\n", 2);
		ret = -1;
	}
	close(fd);
	return (ret);
}
