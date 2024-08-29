/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   render.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: srodrigo <srodrigo@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/08/27 19:19:14 by srodrigo          #+#    #+#             */
/*   Updated: 2024/08/29 18:50:18 by srodrigo         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <math.h>
#include "../../minilibx-linux/mlx_int.h"
#include "../../minilibx-linux/mlx.h"
#include "../internal_types.h"
#include "../render.h"
#include "../utils.h"

// int	ft_render(void *param)
// {
// 	t_hook_params	*hp;

// 	hp = (t_hook_params *) param;
// 	ft_render_pov(hp);
// 	ft_render_minimap(hp->img, hp->map);
// 	// ft_render_player(hp->mlx->img, hp->player);
// 	mlx_put_image_to_window(hp->mlx,
// 		hp->win, hp->img, 0, 0);
// 	return (0);
// }

void	ft_render_pov(t_hook_params *hp)
{
	draw_background(hp->img, hp->ceiling_color);
}

void	ft_render_minimap(t_img *img, const t_map *map)
{
	ft_render_grid(img, map, 0x810202);
	ft_draw_walls(img, map, 0xFFFFFF);
}

void	ft_render_grid(t_img *img, const t_map *map, uint32_t colour)
{
	uint32_t	y;
	uint32_t	x;

	y = 0;
	while (y < map->h)
	{
		x = 0;
		while (x < map->w)
		{
			if (map->mapv[y][x] != '1' && map->mapv[y][x] != ' ')
			{
				if (map->mapv[y - 1][x] != '1')
					ft_render_top(img, x, y, colour);
				if (map->mapv[y][x + 1] != '1')
					ft_render_right(img, x, y, colour);
				if (map->mapv[y + 1][x] != '1')
					ft_render_bottom(img, x, y, colour);
				if (map->mapv[y][x - 1] != '1')
					ft_render_left(img, x, y, colour);
			}
			x++;
		}
		y++;
	}
}

void	ft_draw_walls(t_img *img, const t_map *map, uint32_t colour)
{
	uint32_t	y;
	uint32_t	x;

	y = 0;
	while (y < map->h)
	{
		x = 0;
		while (x < map->w)
		{
			if (map->mapv[y][x] == '1')
			{
				if (y == 0 || map->mapv[y - 1][x] != '1')
					ft_render_top(img, x, y, colour);
				if (x == (map->w - 1) || map->mapv[y][x + 1] != '1')
					ft_render_right(img, x, y, colour);
				if (y == (map->h - 1) || map->mapv[y + 1][x] != '1')
					ft_render_bottom(img, x, y, colour);
				if (x == 0 || map->mapv[y][x - 1] != '1')
					ft_render_left(img, x, y, colour);
			}
			x++;
		}
		y++;
	}
}

void	ft_render_player(t_img *img, const t_player player)
{
	t_pixel		a;
	t_pixel		b;
	t_pixel		c;

	a.colour = 0xFF0000;
	b.colour = 0xFFFFFF;
	c.colour = 0xFFFFFF;
	a.x = player.position.x * (1 << C3D_MAPBLOCK);
	a.y = player.position.y * (1 << C3D_MAPBLOCK);
	b.x = a.x + cosf(player.rad + ft_to_radians(+30)) * (1 << C3D_MAPBLOCK);
	b.y = a.y + sinf(player.rad + ft_to_radians(+30)) * (1 << C3D_MAPBLOCK);
	c.x = a.x + cosf(player.rad + ft_to_radians(-30)) * (1 << C3D_MAPBLOCK);
	c.y = a.y + sinf(player.rad + ft_to_radians(-30)) * (1 << C3D_MAPBLOCK);
	ft_render_line(img, a, b);
	ft_render_line(img, a, c);
	ft_render_line(img, b, c);
}
