/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   dda.c                                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: srodrigo <srodrigo@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/09/01 11:31:07 by srodrigo          #+#    #+#             */
/*   Updated: 2024/09/02 13:17:16 by srodrigo         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <math.h>
#include "../internal_types.h"
#include "../render.h"

t_distance	ft_get_distances_first_step(t_ray ray, t_coord position)
{
	if (ray.dir.x < 0)
		ray.step.x = (position.x - ray.grid.x) * ray.delta.x;
	else
		ray.step.x = (ray.grid.x + 1.0 - position.x) * ray.delta.x;
	if (ray.dir.y < 0)
		ray.step.y = (position.y - ray.grid.y) * ray.delta.y;
	else
		ray.step.y = (ray.grid.y + 1.0 - position.y) * ray.delta.y;
	return (ray.step);
}

t_ray_step	ft_get_hit_x(t_ray ray, t_coord position)
{
	t_ray_step	hit;

	hit.distance = ray.step.x;
	if (ray.increment.x == 1)
		hit.x_texture
			= position.y + (ray.grid.x + 1.0 - position.x) * ray.slope;
	else
		hit.x_texture = position.y + (ray.grid.x - position.x) * ray.slope;
	hit.x_texture = fmodf(hit.x_texture, 1.0);
	if (ray.increment.x == 1)
		hit.side = EAST;
	else
		hit.side = WEST;
	return (hit);
}

t_ray_step	ft_get_hit_y(t_ray ray, t_coord position)
{
	t_ray_step	hit;

	hit.distance = ray.step.y;
	if (ray.increment.y == 1)
		hit.x_texture
			= position.x + (ray.grid.y + 1.0 - position.y) / ray.slope;
	else
		hit.x_texture = position.x + (ray.grid.y - position.y) / ray.slope;
	hit.x_texture = fmodf(hit.x_texture, 1.0);
	if (ray.increment.y == 1)
		hit.side = SOUTH;
	else
		hit.side = NORTH;
	return (hit);
}
