/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   clean_config.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: srodrigo <srodrigo@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/08/20 21:33:52 by algarrig          #+#    #+#             */
/*   Updated: 2024/09/06 12:23:57 by algarrig         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <stdlib.h>
#include "../internal_types.h"
#include "../ft.h"

void	ft_clean_config(t_config *config)
{
	free((void *)config->no_wall_texture_path);
	free((void *)config->so_wall_texture_path);
	free((void *)config->ea_wall_texture_path);
	free((void *)config->we_wall_texture_path);
	config->no_wall_texture_path = NULL;
	config->so_wall_texture_path = NULL;
	config->ea_wall_texture_path = NULL;
	config->we_wall_texture_path = NULL;
}

void	ft_clean(t_hook_params *hp)
{
	if (hp->config)
		ft_clean_config(hp->config);
	if (hp->img)
		mlx_destroy_image(hp->mlx, hp->img);
	if (hp->wall_textures)
		mlx_destroy_image(hp->mlx, hp->wall_textures);
	if (hp->win)
		mlx_destroy_window(hp->mlx, hp->win);
	if (hp->mlx)
		(mlx_destroy_display(hp->mlx), free(hp->mlx));
	if (hp->map->mapv)
		ft_freesplit((char **)hp->map->mapv);
}
