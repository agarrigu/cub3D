/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   render_utils.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: srodrigo <srodrigo@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/08/28 11:21:53 by srodrigo          #+#    #+#             */
/*   Updated: 2024/08/29 11:12:30 by srodrigo         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../internal_types.h"
#include "../render.h"

void	draw_background(t_img *img, int colour)
{
	uint32_t	y;
	t_line		line;

	line.start.x = 0;
	line.end.x = WIN_WIDTH - 1;
	y = 0;
	while (y < WIN_HEIGHT)
	{
		line.start.y = y;
		line.end.y = y;
		ft_render_horizontal_line(img, line, colour);
		y++;
	}
}

	/*int	pixel = (y * img->size_line) + (x * 4);

	if (img->image->byte_order == 1) // Most significant (Alpha) byte first
    {
        img->data[pixel + 0] = (colour >> 24);
        img->data[pixel + 1] = (colour >> 16) & 0xFF;
        img->data[pixel + 2] = (colour >> 8) & 0xFF;
        img->data[pixel + 3] = (colour) & 0xFF;
    }
    else if (img->image->byte_order == 0)// Least significant (Blue) byte first
    {
        img->data[pixel + 0] = (colour) & 0xFF;
        img->data[pixel + 1] = (colour >> 8) & 0xFF;
        img->data[pixel + 2] = (colour >> 16) & 0xFF;
        img->data[pixel + 3] = (colour >> 24);
    }*/
void	ft_put_pixel_image(t_img *img, int x, int y, int colour)
{
	int	offset;

	offset = (img->size_line * y) + (x * (img->bpp / 8));
	*((unsigned int *)(offset + img->data)) = colour;
}

