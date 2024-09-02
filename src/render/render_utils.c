/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   render_utils.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: srodrigo <srodrigo@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/08/28 11:21:53 by srodrigo          #+#    #+#             */
/*   Updated: 2024/09/02 13:05:54 by srodrigo         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../internal_types.h"
#include "../render.h"

void	ft_put_pixel_image(t_img *img, uint32_t x, uint32_t y, t_argb colour)
{
	int	offset;

	offset = (img->size_line * y) + (x * (img->bpp / 8));
	*((uint32_t *)(offset + img->data)) = colour;
}

t_argb	ft_get_pixel_image(t_img *img, uint32_t x, uint32_t y)
{
	int	offset;

	offset = (img->size_line * y) + (x * (img->bpp / 8));
	return (*((uint32_t *)(offset + img->data)));
}
