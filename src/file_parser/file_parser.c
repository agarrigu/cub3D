/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   file_parser.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: srodrigo <srodrigo@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/08/20 12:25:08 by algarrig          #+#    #+#             */
/*   Updated: 2024/09/02 17:10:42 by algarrig         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <math.h>
#include <fcntl.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <stdbool.h>
#include "../ft.h"
#include "../internal_types.h"
#include "file_parser_util.h"

t_player	ft_extract_player(const t_map *map)
{
	uint32_t	i;
	uint32_t	j;
	float		direction;
	int			flag;

	i = 0;
	direction = 0;
	flag = 1;
	while (flag && ++i < map->h)
	{
		j = 0;
		while (flag && ++j < map->w)
		{
			if (ft_iscardir(map->mapv[i][j]))
				flag = 0;
		}
	}
	if (map->mapv[i][j] == 'S')
		direction = M_PI_2;
	else if (map->mapv[i][j] == 'W')
		direction = M_PI;
	else if (map->mapv[i][j] == 'N')
		direction = (M_PI * 3) / 2;
	return ((t_player){(t_coord){j + .5, i + .5}, direction});
}

static int	tf_parse_map(int fd, t_map *map)
{
	char		*line;
	t_list		*lst;

	line = ft_strdup("\n");
	lst = NULL;
	while (*line == '\n' && (free(line), 42))
		line = ft_get_next_line(fd);
	while (line)
	{
		ft_lstadd_back(&lst, ft_lstnew(line));
		line = ft_get_next_line(fd);
	}
	map->mapv = ft_extract_map(lst, &map->w, &map->h);
	ft_lstclear(&lst, &ft_clear_void);
	if (!ft_map_valid_chars(map)
		|| !ft_map_one_play(map)
		|| !ft_map_valid_layout(map))
		return (-1);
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

	ft_bzero(config, sizeof(*config));
	ft_bzero(map, sizeof(*map));
	if (ft_strlen(path) < 5 || ft_strcmp(".cub", path + ft_strlen(path) - 4))
		return (ft_putstr_fd("Error\nArgument must be .cub file\n", 2), -1);
	ret = 0;
	fd = open(path, O_RDONLY);
	if (-1 == fd)
		return (perror("Error\nWhile trying to open .cub file\n"), -1);
	if (-1 == tf_parse_config(fd, config))
	{
		ft_putstr_fd("Error\nWhile trying to parse .cub file's config.\n", 2);
		ret = -1;
	}
	else if (-1 == tf_parse_map(fd, map))
	{
		ft_putstr_fd("Error\nWhile trying to parse .cub file's map.\n", 2);
		ret = -1;
	}
	close(fd);
	return (ret);
}
