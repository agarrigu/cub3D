/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   render_utils.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: srodrigo <srodrigo@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/08/28 11:21:53 by srodrigo          #+#    #+#             */
/*   Updated: 2024/09/01 18:40:27 by algarrig         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../internal_types.h"
#include "../render.h"

void	draw_background(t_img *img, int colour)
{
	t_pixel		a;
	t_pixel		b;

	a.x = 0;
	a.y = 0;
	a.colour = colour;
	b.x = WIN_WIDTH - 1;
	while (a.y < WIN_HEIGHT)
	{
		b.y = a.y;
		ft_render_horizontal_line(img, a, b);
		a.y++;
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

t_argb	ft_down_shift_color(t_argb color, int shift)
{
	t_argb	mask;

	color >>= shift;
	mask = 0xff >> shift;
	color &= mask | (mask << 8) | (mask << 16);
	return (color);
}
