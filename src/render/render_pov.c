/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   render_pov.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: srodrigo <srodrigo@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/08/29 19:57:28 by srodrigo          #+#    #+#             */
/*   Updated: 2024/09/01 17:52:06 by srodrigo         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <math.h>
#include "../internal_types.h"
#include "../render.h"

t_ray	ft_get_next_ray(const t_camera camera, const t_coord position)
{
	t_ray		ray;

	ray.dir = ft_get_ray_vector(camera);
	ray.grid = ft_get_grid_coordinate(position);
	ray.increment = ft_get_ray_increments(ray.dir);
	ray.delta = ft_get_distances_step_grid(ray.dir);
	ray.slope = ft_get_slope(ray.dir.x, ray.dir.y);
	return (ray);
}

t_ray_step	ft_dda(t_ray ray, const t_hook_params *hp)
{
	ray.step = ft_get_distances_first_step(ray, hp->player.position);
	while (42)
	{
		if (ray.step.x < ray.step.y)
		{
			ray.grid.x += ray.increment.x;
			if (hp->map->mapv[ray.grid.y][ray.grid.x] == '1')
				return (ft_get_hit_x(ray, hp->player.position));
			ray.step.x += ray.delta.x;
		}
		else
		{
			ray.grid.y += ray.increment.y;
			if (hp->map->mapv[ray.grid.y][ray.grid.x] == '1')
				return (ft_get_hit_y(ray, hp->player.position));
			ray.step.y += ray.delta.y;
		}
	}
}

void	ft_render_pov_column(t_camera camera, t_ray_step hit, t_hook_params *hp)
{
	static int	i = 0;
	float		wall_height;
	int			wall_top;
	int			wall_bottom;

	wall_height = camera.height_ratio / hit.distance;
	wall_top = -wall_height / 2 + (WIN_HEIGHT >> 1);
	if (wall_top < 0)
		wall_top = 0;
	wall_bottom = wall_height / 2 + (WIN_HEIGHT >> 1);
	if (wall_bottom >= WIN_HEIGHT)
		wall_bottom = WIN_HEIGHT - 1;
	if (wall_top > 0)
		ft_render_ceiling(hp->img, i, wall_top - 1, hp->ceiling_color);
	ft_render_wall(hp->img, i, wall_top, wall_bottom, hit.side);
	if (wall_bottom < WIN_HEIGHT - 1)
		ft_render_floor(hp->img, i, wall_bottom - 1, hp->floor_color);
	i++;
	if (i == WIN_WIDTH)
		i = 0;
}
