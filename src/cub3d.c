/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cub3d.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: srodrigo <srodrigo@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/08/20 13:49:29 by algarrig          #+#    #+#             */
/*   Updated: 2024/08/28 19:04:38 by srodrigo         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <stdlib.h>
# include "../minilibx-linux/mlx.h"
#include "cleaners.h"
#include "file_parser.h"
#include "ft.h"
#include "internal_types.h"
#include "key_handlers.h"

int	ft_render(void *param)
{
	(void) param;
	return (0);
}

static int	tf_loop(t_hook_params *hp)
{
	mlx_hook(hp->win, 17, 0L, mlx_loop_end, hp->mlx);
	mlx_key_hook(hp->win, ft_key_handler, hp);
	mlx_loop_hook(hp->mlx, ft_render, hp);
	mlx_loop(hp->mlx);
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
	hp.win = mlx_new_window(hp.mlx, WIN_WIDTH, WIN_HEIGHT, "cub3d");
	hp.img = mlx_new_image(hp.mlx, WIN_WIDTH, WIN_HEIGHT);
	// hp.wall_textures = ft_create_wall_texture(&config);
	tf_loop(&hp);
	// mlx_destroy_image(hp.mlx, hp.wall_textures);
	mlx_destroy_image(hp.mlx, hp.img);
	mlx_destroy_window(hp.mlx, hp.win);
	(mlx_destroy_display(hp.mlx), free(hp.mlx));
	ft_clean_config(&config);
	ft_freesplit((char **)map.mapv);
	return (0);
}
