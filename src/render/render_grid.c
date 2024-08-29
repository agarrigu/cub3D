/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   render_grid.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: srodrigo <srodrigo@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/08/29 10:49:39 by srodrigo          #+#    #+#             */
/*   Updated: 2024/08/29 18:50:55 by srodrigo         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../minilibx-linux/mlx_int.h"
#include "../render.h"

void	ft_render_top(t_img *img, u_int32_t x, u_int32_t y, uint32_t colour)
{
	t_pixel	a;
	t_pixel	b;

	a.colour = colour;
	a.x = x << C3D_MAPBLOCK;
	a.y = y << C3D_MAPBLOCK;
	b.x = ((x + 1) << C3D_MAPBLOCK) - 1;
	ft_render_horizontal_line(img, a, b);
}

void	ft_render_right(t_img *img, u_int32_t x, u_int32_t y, uint32_t colour)
{
	t_pixel	a;
	t_pixel	b;

	a.colour = colour;
	a.x = ((x + 1) << C3D_MAPBLOCK) - 1;
	a.y = y << C3D_MAPBLOCK;
	b.y = ((y + 1) << C3D_MAPBLOCK) - 1;
	ft_render_vertical_line(img, a, b);
}

void	ft_render_bottom(t_img *img, u_int32_t x, u_int32_t y, uint32_t colour)
{
	t_pixel	a;
	t_pixel	b;

	a.colour = colour;
	a.x = x << C3D_MAPBLOCK;
	a.y = ((y + 1) << C3D_MAPBLOCK) - 1;
	b.x = ((x + 1) << C3D_MAPBLOCK) - 1;
	ft_render_horizontal_line(img, a, b);
}

void	ft_render_left(t_img *img, u_int32_t x, u_int32_t y, uint32_t colour)
{
	t_pixel	a;
	t_pixel	b;

	a.colour = colour;
	a.x = x << C3D_MAPBLOCK;
	a.y = y << C3D_MAPBLOCK;
	b.y = ((y + 1) << C3D_MAPBLOCK) - 1;
	ft_render_vertical_line(img, a, b);
}
