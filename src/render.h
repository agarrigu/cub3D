/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   render.h                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: srodrigo <srodrigo@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/08/27 19:19:29 by srodrigo          #+#    #+#             */
/*   Updated: 2024/09/02 17:21:52 by srodrigo         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef RENDER_H
# define RENDER_H

# include "../minilibx-linux/mlx_int.h"
# include "internal_types.h"
# define C3D_MAPBLOCK	4
# define MAP_COLOUR		0xffffff
# define GRID_COLOUR	0xf0f8ff

static const unsigned int	g_mapblock = 1 << C3D_MAPBLOCK;

typedef enum e_side
{
	NORTH,
	EAST,
	SOUTH,
	WEST,
}	t_side;

typedef t_coord				t_vector;
typedef t_coord				t_increment;
typedef t_coord				t_distance;

typedef struct s_wall
{
	float	height;
	int		min;
	int		max;
	int		top;
	int		bottom;
}	t_wall;

typedef struct s_ray_step
{
	float	distance;
	t_side	side;
	float	x_texture;
}	t_ray_step;

typedef struct s_grid
{
	uint32_t	x;
	uint32_t	y;
}	t_grid;

typedef struct s_ray
{
	t_vector	dir;
	t_grid		grid;
	t_increment	increment;
	t_distance	delta;
	float		slope;
	t_distance	step;
}	t_ray;

typedef struct s_camera
{
	t_vector	dir;
	float		plane_vector_modulus;
	t_vector	plane_dir;
	float		height_ratio;
}	t_camera;

typedef struct s_gradient
{
	float	r;
	float	g;
	float	b;
}	t_gradient;

typedef struct s_bresen
{
	int			x1;
	int			y1;
	int			x2;
	int			y2;
	int			run;
	int			raise;
	int			error;
	int			increment;
	int			colour;
	t_gradient	gradient;
}	t_bresen;

typedef struct s_pixel
{
	uint32_t	x;
	uint32_t	y;
	t_argb		colour;
}	t_pixel;

// int		ft_render(void *param);
void		ft_render_pov(t_hook_params *hp);
void		ft_render_minimap(t_img *img, const t_map *map);
void		ft_render_grid(t_img *img, const t_map *map, t_argb colour);
void		ft_render_walls(t_img *img, const t_map *map, t_argb colour);
void		ft_render_player(t_img *img, const t_player player);

// render_pov
t_ray		ft_get_next_ray(const t_camera camera, const t_coord position);
t_ray_step	ft_dda(t_ray ray, const t_hook_params *hp);
void		ft_render_pov_column(t_camera camera, t_ray_step hit,
				t_hook_params *hp);

// ray
t_vector	ft_get_ray_vector(const t_camera camera);
t_grid		ft_get_grid_coordinate(const t_coord position);
t_increment	ft_get_ray_increments(const t_vector ray_dir);
t_distance	ft_get_distances_step_grid(const t_vector ray_dir);
float		ft_get_slope(const float delta_x, const float delta_y);

// dda
t_distance	ft_get_distances_first_step(t_ray ray, t_coord position);
t_ray_step	ft_get_hit_x(t_ray ray, t_coord position);
t_ray_step	ft_get_hit_y(t_ray ray, t_coord position);

// render pov column
void		ft_render_ceiling(t_img *img, uint32_t x,
				uint32_t end, t_argb colour);
void		ft_render_wall(t_hook_params *hp, uint32_t x,
				t_wall wall, t_ray_step hit);
void		ft_render_floor(t_img *img, uint32_t x,
				uint32_t start, t_argb colour);

// render_grid
void		ft_render_top(t_img *img, u_int32_t x,
				u_int32_t y, t_argb colour);
void		ft_render_right(t_img *img, u_int32_t x,
				u_int32_t y, t_argb colour);
void		ft_render_bottom(t_img *img, u_int32_t x,
				u_int32_t y, t_argb colour);
void		ft_render_left(t_img *img, u_int32_t x,
				u_int32_t y, t_argb colour);

// render_grid_bg
void		ft_darken_minimap_area(t_img *img, const t_map *map);

// render_line
void		ft_render_horizontal_line(t_img *img, t_pixel a, t_pixel b);
void		ft_render_vertical_line(t_img *img, t_pixel a, t_pixel b);
void		ft_render_line(t_img *img, t_pixel begin, t_pixel end);

// bresenham
void		draw_high_slope(t_img *img, t_pixel begin, t_pixel end);
void		draw_low_slope(t_img *img, t_pixel begin, t_pixel end);
void		init_bresenham(t_bresen *bre, t_pixel begin, t_pixel end);
void		get_gradient(t_gradient *grad, int colour2, int colour1, int run);
int			get_colour(int colour, t_gradient gradient, int step);

// render_utils
void		ft_put_pixel_image(t_img *img,
				uint32_t x, uint32_t y, t_argb colour);
t_argb		ft_get_pixel_image(t_img *img, uint32_t x, uint32_t y);

#endif /* !RENDER_H */
