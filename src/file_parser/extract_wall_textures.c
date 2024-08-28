/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   extract_wall_textures.c                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: algarrig <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/08/28 15:56:21 by algarrig          #+#    #+#             */
/*   Updated: 2024/08/28 18:31:52 by algarrig         ###   ########.fr       */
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
		wi = i / C3D_TEXTURE_SIZE;
		ft_memcpy(img->data + (i * img->size_line),
			walls[wi] + ((i - C3D_TEXTURE_SIZE * wi) * walls[wi]->size_line),
			img->width * C3D_PIXEL_WIDTH);
		++i;
	}
}

int	tf_assign_walls(void *mlx, const t_config *config, t_img **walls)
{
	int		w;
	int		h;
	int		i;

	i = 0;
	w = 0;
	h = 0;
	while (i < 4)
	{
		walls[i] = (t_img *)mlx_xpm_file_to_image(mlx,
				(char *)config->ea_wall_texture_path, &w, &h);
		if (!walls[i] || w != C3D_TEXTURE_SIZE || w != C3D_TEXTURE_SIZE)
			return (-1);
		++i;
	}
	return (0);
}

t_img	*ft_create_wall_texture(void *mlx, const t_config *config)
{
	t_img	*img;
	t_img	*walls[4];

	img = NULL;
	ft_bzero(walls, sizeof(walls));
	if (0 == tf_assign_walls(mlx, config, walls))
		img = mlx_new_image(mlx, C3D_TEXTURE_SIZE, C3D_TEXTURE_SIZE * 4);
	if (img)
		tf_copy_texture_to_img(walls, img);
	(mlx_destroy_image(mlx, walls[0]), mlx_destroy_image(mlx, walls[1]));
	(mlx_destroy_image(mlx, walls[2]), mlx_destroy_image(mlx, walls[3]));
	return (img);
}
