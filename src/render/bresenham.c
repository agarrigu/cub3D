/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   bresenham.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: srodrigo <srodrigo@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/08/29 17:10:20 by srodrigo          #+#    #+#             */
/*   Updated: 2024/08/29 18:55:51 by srodrigo         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <math.h>
#include "../../minilibx-linux/mlx_int.h"
#include "../render.h"

void	draw_high_slope(t_img *img, t_pixel begin, t_pixel end)
{
	t_bresen	bre;

	init_bresenham(&bre, begin, end);
	bre.raise = bre.x2 - bre.x1;
	bre.run = bre.y2 - bre.y1;
	get_gradient(&bre.gradient, end.colour, begin.colour, bre.run);
	if (bre.raise < 0)
		bre.increment = -1;
	while (bre.y1 <= bre.y2)
	{
		bre.colour = get_colour(begin.colour,
				bre.gradient,
				bre.run - (bre.y2 - bre.y1));
		if (bre.x1 >= 0 && bre.x1 <= WIN_WIDTH && bre.y1
			>= 0 && bre.y1 <= WIN_HEIGHT)
			ft_put_pixel_image(img, bre.x1, bre.y1, bre.colour);
		if (abs(bre.error) >= abs(bre.run))
		{
			bre.x1 += bre.increment;
			bre.error -= bre.increment * bre.run << 1;
		}
		bre.error += bre.raise << 1;
		bre.y1++;
	}
}

void	draw_low_slope(t_img *img, t_pixel begin, t_pixel end)
{
	t_bresen	bre;

	init_bresenham(&bre, begin, end);
	bre.raise = bre.y2 - bre.y1;
	bre.run = bre.x2 - bre.x1;
	get_gradient(&bre.gradient, end.colour, begin.colour, bre.run);
	if (bre.raise < 0)
		bre.increment = -1;
	while (bre.x1 <= bre.x2)
	{
		bre.colour = get_colour(begin.colour,
				bre.gradient,
				bre.run - (bre.x2 - bre.x1));
		if (bre.x1 >= 0 && bre.x1 <= WIN_WIDTH && bre.y1
			>= 0 && bre.y1 <= WIN_HEIGHT)
			ft_put_pixel_image(img, bre.x1, bre.y1, bre.colour);
		if (abs(bre.error) >= abs(bre.run))
		{
			bre.y1 += bre.increment;
			bre.error -= bre.increment * bre.run << 1;
		}
		bre.error += bre.raise << 1;
		bre.x1++;
	}
}

void	init_bresenham(t_bresen *bre, t_pixel begin, t_pixel end)
{
	bre->x1 = begin.x;
	bre->y1 = begin.y;
	bre->x2 = end.x;
	bre->y2 = end.y;
	bre->error = 0;
	bre->increment = 1;
}

void	get_gradient(t_gradient *grad, int colour2, int colour1, int run)
{
	grad->r = ((colour2 >> 16 & 0xFF) - (colour1 >> 16 & 0xFF)) / (float) run;
	grad->g = ((colour2 >> 8 & 0xFF) - (colour1 >> 8 & 0xFF)) / (float) run;
	grad->b = ((colour2 & 0xFF) - (colour1 & 0xFF)) / (float) run;
}

int	get_colour(int colour, t_gradient gradient, int step)
{
	int	r;
	int	g;
	int	b;

	r = roundf((colour >> 16 & 0xFF) + (gradient.r * step));
	g = roundf((colour >> 8 & 0xFF) + (gradient.g * step));
	b = roundf((colour & 0xFF) + (gradient.b * step));
	return (0 | (r << 16) | (g << 8) | b);
}
