/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   render_line.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: srodrigo <srodrigo@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/08/29 11:11:17 by srodrigo          #+#    #+#             */
/*   Updated: 2024/08/29 11:12:52 by srodrigo         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../minilibx-linux/mlx_int.h"
#include "../render.h"

void	ft_render_horizontal_line(t_img *img, t_line line, uint32_t colour)
{
	while (line.start.x <= line.end.x)
	{
		ft_put_pixel_image(img, line.start.x, line.start.y, colour);
		line.start.x++;
	}
}

void	ft_render_vertical_line(t_img *img, t_line line, uint32_t colour)
{
	while (line.start.y <= line.end.y)
	{
		ft_put_pixel_image(img, line.start.x, line.start.y, colour);
		line.start.y++;
	}
}
