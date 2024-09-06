/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cub3d.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: srodrigo <srodrigo@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/08/20 13:49:29 by algarrig          #+#    #+#             */
/*   Updated: 2024/09/06 11:41:26 by srodrigo         ###   ########.fr       */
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
	ft_render_pov(hp);
	ft_render_minimap(hp->img, hp->map);
	ft_render_player(hp->img, hp->player);
	mlx_put_image_to_window(hp->mlx,
		hp->win, hp->img, 0, 0);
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

static void	tf_error_and_clean(char *str, t_hook_params *hp)
{
	ft_putstr_fd(str, STDERR_FILENO);
	ft_clean (hp);
	exit (EXIT_FAILURE);
}

static void	tf_initialize_mlx(t_hook_params *hp, t_config *config)
{
	hp->mlx = mlx_init();
	if (hp->mlx == NULL)
		tf_error_and_clean("Error\nWhile creating the display\n", hp);
	hp->img = mlx_new_image(hp->mlx, WIN_WIDTH, WIN_HEIGHT);
	if (hp->img == NULL)
		tf_error_and_clean("Error\nWhile creating the image\n", hp);
	hp->wall_textures = ft_create_wall_texture(hp->mlx, config);
	if (hp->wall_textures == NULL)
		tf_error_and_clean("Error\nWhile creating the textures\n", hp);
	hp->win = mlx_new_window(hp->mlx, WIN_WIDTH, WIN_HEIGHT, "cub3d");
	if (hp->win == NULL)
		tf_error_and_clean("Error\nWhile creating the window\n", hp);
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
	hp.floor_color = config.floor_color;
	hp.ceiling_color = config.ceiling_color;
	ft_clean_config(&config);
	tf_initialize_mlx(&hp, &config);
	tf_loop(&hp);
	ft_clean(&hp);
	return (0);
}
