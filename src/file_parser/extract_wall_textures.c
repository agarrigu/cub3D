/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   extract_wall_textures.c                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: algarrig <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/08/28 15:56:21 by algarrig          #+#    #+#             */
/*   Updated: 2024/08/28 22:53:16 by algarrig         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../internal_types.h"
#include "../ft.h"

void	tf_copy_texture_to_img(t_img **walls, t_img *img)
{
	int	i;
	int	wi;

	i = 0;
	while (i < img->height)
	{
		wi = i / g_texture_wh;
		ft_memcpy(img->data + (i * img->size_line),
			walls[wi]->data + ((i - g_texture_wh * wi) * walls[wi]->size_line),
			img->width * C3D_PIXEL_WIDTH);
		++i;
	}
}

int	tf_assign_walls(void *mlx, const t_config *config, t_img **walls)
{
	int		w;
	int		h;

	w = 0;
	h = 0;
	walls[0] = (t_img *)mlx_xpm_file_to_image(mlx,
			(char *)config->ea_wall_texture_path, &w, &h);
	if (!walls[0] || w != g_texture_wh || w != g_texture_wh)
		return (-1);
	walls[1] = (t_img *)mlx_xpm_file_to_image(mlx,
			(char *)config->so_wall_texture_path, &w, &h);
	if (!walls[1] || w != g_texture_wh || w != g_texture_wh)
		return (-1);
	walls[2] = (t_img *)mlx_xpm_file_to_image(mlx,
			(char *)config->we_wall_texture_path, &w, &h);
	if (!walls[2] || w != g_texture_wh || w != g_texture_wh)
		return (-1);
	walls[3] = (t_img *)mlx_xpm_file_to_image(mlx,
			(char *)config->no_wall_texture_path, &w, &h);
	if (!walls[3] || w != g_texture_wh || w != g_texture_wh)
		return (-1);
	return (0);
}

t_img	*ft_create_wall_texture(void *mlx, const t_config *config)
{
	t_img	*img;
	t_img	*wall[4];

	img = NULL;
	ft_bzero(wall, sizeof(wall));
	if (0 == tf_assign_walls(mlx, config, wall))
		img = mlx_new_image(mlx, g_texture_wh, g_texture_wh * 4);
	if (img)
		tf_copy_texture_to_img(wall, img);
	(void) (wall[0] && mlx_destroy_image(mlx, wall[0]));
	(void) (wall[1] && mlx_destroy_image(mlx, wall[1]));
	(void) (wall[2] && mlx_destroy_image(mlx, wall[2]));
	(void) (wall[3] && mlx_destroy_image(mlx, wall[3]));
	return (img);
}
