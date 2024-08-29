/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   render_line.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: srodrigo <srodrigo@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/08/29 11:11:17 by srodrigo          #+#    #+#             */
/*   Updated: 2024/08/29 18:52:05 by srodrigo         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../minilibx-linux/mlx_int.h"
#include "../render.h"

void	ft_render_horizontal_line(t_img *img, t_pixel a, t_pixel b)
{
	while (a.x <= b.x)
	{
		ft_put_pixel_image(img, a.x, a.y, a.colour);
		a.x++;
	}
}

void	ft_render_vertical_line(t_img *img, t_pixel a, t_pixel b)
{
	while (a.y <= b.y)
	{
		ft_put_pixel_image(img, a.x, a.y, a.colour);
		a.y++;
	}
}

void	ft_render_line(t_img *img, t_pixel begin, t_pixel end)
{
	int	total_run;
	int	total_raise;

	total_run = end.x - begin.x;
	total_raise = end.y - begin.y;
	if (abs(total_raise) > abs(total_run))
	{
		if (begin.y > end.y)
			draw_high_slope(img, end, begin);
		else
			draw_high_slope(img, begin, end);
	}
	else
	{
		if (begin.x > end.x)
			draw_low_slope(img, end, begin);
		else
			draw_low_slope(img, begin, end);
	}
}
