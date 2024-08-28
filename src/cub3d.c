/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cub3d.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: algarrig <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/08/20 13:49:29 by algarrig          #+#    #+#             */
/*   Updated: 2024/08/28 14:03:19 by algarrig         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cleaners.h"
#include "file_parser.h"
#include "ft.h"
#include "mlx.h"

static int	tf_loop(const t_map *map, const t_config *config)
{
	(void) map;
	(void) config;
	return (0);
}

int	main(int argc, char **argv)
{
	t_map		map;
	t_config	config;
	t_player	player;

	if (argc != 2)
		return (ft_putstr_fd("Error\nMust pass one .cub file as arg\n", 2), 1);
	if (0 == ft_parse_file(argv[1], &map, &config))
		player = ft_extract_player(&map);
	(void) player;
	tf_loop(&map, &config);
	ft_clean_config(&config);
	ft_freesplit((char **)map.mapv);
	return (0);
}
