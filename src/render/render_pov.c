/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   render_pov.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: srodrigo <srodrigo@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/08/29 19:57:28 by srodrigo          #+#    #+#             */
/*   Updated: 2024/09/02 16:51:51 by srodrigo         ###   ########.fr       */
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
			if (hp->map->mapv[ray.grid.y][ray.grid.x + (int)ray.increment.x]
				== '1')
				return (ft_get_hit_x(ray, hp->player.position));
			ray.grid.x += ray.increment.x;
			ray.step.x += ray.delta.x;
		}
		else
		{
			if (hp->map->mapv[ray.grid.y + (int)ray.increment.y][ray.grid.x]
				== '1')
				return (ft_get_hit_y(ray, hp->player.position));
			ray.grid.y += ray.increment.y;
			ray.step.y += ray.delta.y;
		}
	}
}

void	ft_render_pov_column(t_camera camera, t_ray_step hit, t_hook_params *hp)
{
	static int	i = 0;
	t_wall		wall;

	wall.height = camera.height_ratio / hit.distance;
	wall.min = -wall.height / 2 + (WIN_HEIGHT >> 1);
	wall.top = wall.min;
	wall.max = wall.height / 2 + (WIN_HEIGHT >> 1);
	wall.bottom = wall.max;
	if (wall.top < 0)
		wall.top = 0;
	if (wall.bottom >= WIN_HEIGHT)
		wall.bottom = WIN_HEIGHT - 1;
	if (wall.top > 0)
		ft_render_ceiling(hp->img, i, wall.top - 1, hp->ceiling_color);
	ft_render_wall(hp, i, wall, hit);
	if (wall.bottom < WIN_HEIGHT - 1)
		ft_render_floor(hp->img, i, wall.bottom - 1, hp->floor_color);
	i++;
	if (i == WIN_WIDTH)
		i = 0;
}
