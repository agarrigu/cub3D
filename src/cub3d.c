/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cub3d.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: algarrig <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/08/20 13:49:29 by algarrig          #+#    #+#             */
/*   Updated: 2024/08/28 22:55:42 by algarrig         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <stdlib.h>
#include "cleaners.h"
#include "file_parser.h"
#include "ft.h"
#include "internal_types.h"

static int	tf_loop(t_hook_params *hp)
{
	(void) hp;
	return (0);
}

int	main(int argc, char **argv)
{
	t_config		config;
	t_hook_params	hp;
	t_map			map;

	if (argc != 2)
		return (ft_putstr_fd("Error\nMust pass one .cub file as arg\n", 2), 1);
	if (-1 == ft_parse_file(argv[1], &map, &config))
		return (ft_clean_config(&config), ft_freesplit((char **)map.mapv), 1);
	ft_bzero(&hp, sizeof(hp));
	hp.player = ft_extract_player(&map);
	hp.map = &map;
	hp.mlx = mlx_init();
	hp.wall_textures = ft_create_wall_texture(hp.mlx, &config);
	hp.floor_color = config.floor_color;
	hp.ceiling_color = config.ceiling_color;
	ft_clean_config(&config);
	tf_loop(&hp);
	mlx_destroy_image(hp.mlx, hp.wall_textures);
	(mlx_destroy_display(hp.mlx), free(hp.mlx));
	ft_freesplit((char **)map.mapv);
	return (0);
}
