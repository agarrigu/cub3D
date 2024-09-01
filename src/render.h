/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   render.h                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: srodrigo <srodrigo@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/08/27 19:19:29 by srodrigo          #+#    #+#             */
/*   Updated: 2024/09/01 18:40:18 by algarrig         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef RENDER_H
# define RENDER_H

# include "../minilibx-linux/mlx_int.h"
# include "internal_types.h"
# define C3D_MAPBLOCK	4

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
	uint16_t	x;
	uint32_t	y;
	t_argb		colour;
}	t_pixel;

// int		ft_render(void *param);
void	ft_render_pov(t_hook_params *cub3d);
void	ft_render_minimap(t_img *img, const t_map *map);
void	ft_render_grid(t_img *img, const t_map *map, uint32_t colour);
void	ft_draw_walls(t_img *img, const t_map *map, uint32_t colour);
void	ft_render_player(t_img *img, const t_player player);

// render_grid
void	ft_render_top(t_img *img, u_int32_t x, u_int32_t y, uint32_t colour);
void	ft_render_right(t_img *img, u_int32_t x, u_int32_t y, uint32_t colour);
void	ft_render_bottom(t_img *img, u_int32_t x, u_int32_t y, uint32_t colour);
void	ft_render_left(t_img *img, u_int32_t x, u_int32_t y, uint32_t colour);

// render_line
void	ft_render_horizontal_line(t_img *img, t_pixel a, t_pixel b);
void	ft_render_vertical_line(t_img *img, t_pixel a, t_pixel b);
void	ft_render_line(t_img *img, t_pixel begin, t_pixel end);

// bresenham
void	draw_high_slope(t_img *img, t_pixel begin, t_pixel end);
void	draw_low_slope(t_img *img, t_pixel begin, t_pixel end);
void	init_bresenham(t_bresen *bre, t_pixel begin, t_pixel end);
void	get_gradient(t_gradient *grad, int colour2, int colour1, int run);
int		get_colour(int colour, t_gradient gradient, int step);

// render_utils
void	draw_background(t_img *img, int colour);
void	ft_put_pixel_image(t_img *img, int x, int y, int colour);
t_argb	ft_down_shift_color(t_argb color, int shift);

#endif /* !RENDER_H */
