/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   render_grid.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: srodrigo <srodrigo@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/08/29 10:49:39 by srodrigo          #+#    #+#             */
/*   Updated: 2024/08/29 11:09:53 by srodrigo         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../minilibx-linux/mlx_int.h"
#include "../render.h"

void	ft_render_top(t_img *img, u_int32_t x, u_int32_t y, uint32_t colour)
{
	t_line	line;

	line.start.x = x << C3D_MAPBLOCK;
	line.start.y = y << C3D_MAPBLOCK;
	line.end.x = ((x + 1) << C3D_MAPBLOCK) - 1;
	line.end.y = line.start.y;
	ft_render_horizontal_line(img, line, colour);
}

void	ft_render_right(t_img *img, u_int32_t x, u_int32_t y, uint32_t colour)
{
	t_line	line;

	line.start.x = ((x + 1) << C3D_MAPBLOCK) - 1;
	line.start.y = y << C3D_MAPBLOCK;
	line.end.x = line.start.x;
	line.end.y = ((y + 1) << C3D_MAPBLOCK) - 1;
	ft_render_vertical_line(img, line, colour);
}

void	ft_render_bottom(t_img *img, u_int32_t x, u_int32_t y, uint32_t colour)
{
	t_line	line;

	line.start.x = x << C3D_MAPBLOCK;
	line.start.y = ((y + 1) << C3D_MAPBLOCK) - 1;
	line.end.x = ((x + 1) << C3D_MAPBLOCK) - 1;
	line.end.y = line.start.y;
	ft_render_horizontal_line(img, line, colour);
}

void	ft_render_left(t_img *img, u_int32_t x, u_int32_t y, uint32_t colour)
{
	t_line	line;

	line.start.x = x << C3D_MAPBLOCK;
	line.start.y = y << C3D_MAPBLOCK;
	line.end.x = line.start.x;
	line.end.y = ((y + 1) << C3D_MAPBLOCK) - 1;
	ft_render_vertical_line(img, line, colour);
}
