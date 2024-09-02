/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   render_grid_bg.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: algarrig <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/09/01 21:33:46 by algarrig          #+#    #+#             */
/*   Updated: 2024/09/02 17:27:53 by algarrig         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../internal_types.h"
#include "../render.h"

static void	ft_down_shift_color(t_argb *pixel, int shift)
{
	t_argb	mask;
	t_argb	color;

	color = *pixel;
	color >>= shift;
	mask = 0xff >> shift;
	color &= mask | (mask << 8) | (mask << 16);
	*pixel = color;
}

static void	ft_darken_grid(t_img *img, char *topleft, int shift)
{
	t_grid	git;
	char	*cit;

	cit = topleft;
	git.y = 0;
	while (git.y < g_mapblock)
	{
		git.x = 0;
		topleft = cit;
		while (git.x < g_mapblock)
		{
			ft_down_shift_color((t_argb *)cit, shift);
			cit += 4;
			++git.x;
		}
		cit = topleft;
		cit += img->size_line;
		++git.y;
	}
}

void	ft_darken_minimap_area(t_img *img, const t_map *map)
{
	t_grid	it;
	char	*topleft;

	it.y = 0;
	while (it.y < map->h)
	{
		it.x = 0;
		while (it.x < map->w)
		{
			if (map->mapv[it.y][it.x] != 0x20)
			{
				topleft = img->data + (it.y * img->size_line * g_mapblock
						+ it.x * g_mapblock * C3D_PIXEL_WIDTH);
				if (map->mapv[it.y][it.x] == '1')
					ft_darken_grid(img, topleft, 2);
				else
					ft_darken_grid(img, topleft, 1);
			}
			++it.x;
		}
		++it.y;
	}
}
