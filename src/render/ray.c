/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ray.c                                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: srodrigo <srodrigo@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/09/01 01:02:30 by srodrigo          #+#    #+#             */
/*   Updated: 2024/09/01 01:19:35 by srodrigo         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <math.h>
#include "../internal_types.h"
#include "../render.h"

t_vector	ft_get_ray_vector(const t_camera camera)
{
	float		camera_x;
	static int	i = 0;
	t_vector	ray_dir;

	camera_x = (i << 1) / (float) WIN_WIDTH - 1;
	i++;
	if (i == WIN_WIDTH)
		i = 0;
	ray_dir.x = (camera.dir.x + camera.plane_dir.x * camera_x);
	ray_dir.y = (camera.dir.y + camera.plane_dir.y * camera_x);
	return (ray_dir);
}

t_grid	ft_get_grid_coordinate(const t_coord position)
{
	t_grid	map_grid;

	map_grid.x = position.x;
	map_grid.y = position.y;
	return (map_grid);
}

t_increment	ft_get_ray_increments(const t_vector ray_dir)
{
	t_increment	increment;

	if (ray_dir.x < 0)
		increment.x = -1;
	else
		increment.x = 1;
	if (ray_dir.y < 0)
		increment.y = -1;
	else
		increment.y = 1;
	return (increment);
}

t_distance	ft_get_distances_step_grid(const t_vector ray_dir)
{
	t_distance	delta;

	if (ray_dir.x == 0)
		delta.x = INFINITY;
	else
		delta.x = fabs(1.0 / ray_dir.x);
	if (ray_dir.y == 0)
		delta.y = INFINITY;
	else
		delta.y = fabs(1.0 / ray_dir.y);
	return (delta);
}

float	ft_get_slope(float delta_x, float delta_y)
{
	float	slope;

	if (delta_x == 0)
		slope = INFINITY;
	else
		slope = (delta_y / delta_x);
	return (slope);
}
