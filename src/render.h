/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   render.h                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: srodrigo <srodrigo@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/08/27 19:19:29 by srodrigo          #+#    #+#             */
/*   Updated: 2024/08/29 11:11:49 by srodrigo         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef RENDER_H
# define RENDER_H

# include "../minilibx-linux/mlx_int.h"
# include "internal_types.h"
# define C3D_MAPBLOCK	4

typedef struct s_pixel
{
	uint16_t	x;
	uint32_t	y;
}	t_pixel;

typedef struct s_line
{
	t_pixel	start;
	t_pixel	end;
}	t_line;

// int		ft_render(void *param);
void	ft_render_pov(t_hook_params *cub3d);
void	ft_render_minimap(t_img *img, const t_map *map);
void	ft_render_grid(t_img *img, const t_map *map, uint32_t colour);
void	ft_draw_walls(t_img *img, const t_map *map, uint32_t colour);
void	ft_render_player(t_img *img, t_player *player);

// render_grid
void	ft_render_top(t_img *img, u_int32_t x, u_int32_t y, uint32_t colour);
void	ft_render_right(t_img *img, u_int32_t x, u_int32_t y, uint32_t colour);
void	ft_render_bottom(t_img *img, u_int32_t x, u_int32_t y, uint32_t colour);
void	ft_render_left(t_img *img, u_int32_t x, u_int32_t y, uint32_t colour);

// render_line
void	ft_render_horizontal_line(t_img *img, t_line line, uint32_t colour);
void	ft_render_vertical_line(t_img *img, t_line line, uint32_t colour);

// render_utils
void	draw_background(t_img *img, int colour);
void	ft_put_pixel_image(t_img *img, int x, int y, int colour);

#endif /* !RENDER_H */
