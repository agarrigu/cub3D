/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   render_pov_column.c                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: srodrigo <srodrigo@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/09/01 13:08:35 by srodrigo          #+#    #+#             */
/*   Updated: 2024/09/02 13:58:04 by srodrigo         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <math.h>
#include "../internal_types.h"
#include "../render.h"

void	ft_render_ceiling(t_img *img, uint32_t x,
	uint32_t end, u_int32_t colour)
{
	t_pixel	a;
	t_pixel	b;

	a.colour = colour;
	a.x = x;
	a.y = 0;
	b.y = end;
	ft_render_vertical_line(img, a, b);
}

void	ft_render_wall(t_hook_params *hp,
			uint32_t x, t_wall wall, t_ray_step hit)
{
	int			y;
	t_argb		colour;
	uint32_t	text_x;
	uint32_t	text_y;
	uint16_t	offset;

	y = wall.top;
	while (y <= wall.bottom)
	{
		text_x = hit.x_texture * g_texture_wh;
		text_y = fmodf((y - wall.min) * 2.0
				/ (wall.max - wall.min), 1.0) * g_texture_wh;
		if (hit.side == NORTH)
			offset = g_north_offset;
		else if (hit.side == EAST)
			offset = g_east_offset;
		else if (hit.side == SOUTH)
			offset = g_south_offset;
		else
			offset = g_west_offset;
		colour = ft_get_pixel_image(hp->wall_textures, text_x, text_y + offset);
		ft_put_pixel_image(hp->img, x, y, colour);
		y++;
	}
}

void	ft_render_floor(t_img *img, uint32_t x,
			uint32_t start, u_int32_t colour)
{
	t_pixel	a;
	t_pixel	b;

	a.colour = colour;
	a.x = x;
	a.y = start;
	b.y = WIN_HEIGHT - 1;
	ft_render_vertical_line(img, a, b);
}
