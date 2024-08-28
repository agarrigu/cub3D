/* ************************************************************************** */
/*																			*/
/*														:::	  ::::::::   */
/*   internal_types.h                                   :+:      :+:    :+:   */
/*													+:+ +:+		 +:+	 */
/*   By: srodrigo <srodrigo@student.42.fr>		  +#+  +:+	   +#+		*/
/*												+#+#+#+#+#+   +#+		   */
/*   Created: 2024/08/20 12:29:27 by algarrig		  #+#	#+#			 */
/*   Updated: 2024/08/28 17:11:17 by algarrig         ###   ########.fr       */
/*																			*/
/* ************************************************************************** */

#ifndef INTERNAL_TYPES_H
# define INTERNAL_TYPES_H
# define C3D_BLOCK_SIZE 64
# define WIN_WIDTH		1680
# define WIN_HEIGHT		993
# define FOV			60
# include <stdint.h>
# include <stdbool.h>
# include "../minilibx-linux/mlx.h"
# include "../minilibx-linux/mlx_int.h"

typedef uint32_t	t_argb;

typedef struct s_config
{
	const char	*no_wall_texture_path;
	const char	*so_wall_texture_path;
	const char	*we_wall_texture_path;
	const char	*ea_wall_texture_path;
	t_argb		floor_color;
	t_argb		ceiling_color;
	bool		floor_color_set;
	bool		ceiling_color_set;
}	t_config;

typedef struct s_coord
{
	float	x;
	float	y;
}	t_coord;

typedef struct s_player
{
	t_coord	position;
	float	rad;
}	t_player;

typedef struct s_map
{
	uint32_t	w;
	uint32_t	h;
	const char	**mapv;
}	t_map;

typedef struct s_hook_params
{
	void		*mlx;
	void		*win;
	t_img		*img;
	t_img		*wall_textures;
	t_map		*map;
	t_argb		floor_color;
	t_argb		ceiling_color;
	t_player	player;
}	t_hook_params;

#endif /* !INTERNAL_TYPES_H */
