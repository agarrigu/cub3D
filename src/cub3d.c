/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cub3d.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: srodrigo <srodrigo@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/08/20 13:49:29 by algarrig          #+#    #+#             */
/*   Updated: 2024/08/29 17:17:39 by algarrig         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <stdlib.h>
#include "../minilibx-linux/mlx.h"
#include "cleaners.h"
#include "file_parser.h"
#include "ft.h"
#include "internal_types.h"
#include "key_handlers.h"
#include "render.h"
#include "utils.h"

static int	tf_render(void *param)
{
	t_hook_params	*hp;

	hp = (t_hook_params *) param;
	ft_update_state(hp);
	//ft_render_pov(hp);
	ft_render_minimap(hp->img, hp->map);
	// ft_render_player(hp->mlx->img, hp->player);
	mlx_put_image_to_window(hp->mlx,
		hp->win, hp->img, 0, 0);
	// for debuging
	char s[1024];
	ft_bzero(s, sizeof(s));
	sprintf(s, "player x: %f y: %f rad: %f", hp->player.position.x, hp->player.position.y, hp->player.rad);
	mlx_string_put(hp->mlx, hp->win, 12, WIN_HEIGHT - 32, 0x00ffffff, s);
	ft_usleep(16666);
	return (0);
}

static int	tf_loop(t_hook_params *hp)
{
	mlx_hook(hp->win, 17, 0L, mlx_loop_end, hp->mlx);
	mlx_hook(hp->win, KeyPress, KeyPressMask, ft_keypress_handler, hp);
	mlx_hook(hp->win, KeyRelease, KeyReleaseMask, ft_keyrelease_handler, hp);
	mlx_loop_hook(hp->mlx, tf_render, hp);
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
	hp.wall_textures = ft_create_wall_texture(hp.mlx, &config);
	hp.floor_color = config.floor_color;
	hp.ceiling_color = config.ceiling_color;
	ft_clean_config(&config);
	tf_loop(&hp);
	mlx_destroy_image(hp.mlx, hp.img);
	mlx_destroy_image(hp.mlx, hp.wall_textures);
	mlx_destroy_window(hp.mlx, hp.win);
	(mlx_destroy_display(hp.mlx), free(hp.mlx));
	ft_freesplit((char **)map.mapv);
	return (0);
}
