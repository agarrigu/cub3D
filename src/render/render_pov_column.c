/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   render_pov_column.c                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: srodrigo <srodrigo@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/09/01 13:08:35 by srodrigo          #+#    #+#             */
/*   Updated: 2024/09/01 18:06:14 by srodrigo         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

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

void	ft_render_wall(t_img *img, uint32_t start, u_int32_t end, t_side side)
{
	static int	i = 0;
	t_pixel		a;
	t_pixel		b;

	if (side == NORTH)
		a.colour = 0xFFFFFF;
	else if (side == EAST)
		a.colour = 0x0000FF;
	else if (side == SOUTH)
		a.colour = 0x00FF00;
	else
		a.colour = 0xFF0000;
	a.x = i;
	a.y = start;
	b.y = end;
	ft_render_vertical_line(img, a, b);
	i++;
	if (i == WIN_WIDTH)
		i = 0;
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
