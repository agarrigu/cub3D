/* ************************************************************************** */
/*																			*/
/*														:::	  ::::::::   */
/*   internal_types.h								   :+:	  :+:	:+:   */
/*													+:+ +:+		 +:+	 */
/*   By: srodrigo <srodrigo@student.42.fr>		  +#+  +:+	   +#+		*/
/*												+#+#+#+#+#+   +#+		   */
/*   Created: 2024/08/20 12:29:27 by algarrig		  #+#	#+#			 */
/*   Updated: 2024/08/22 17:49:28 by srodrigo		 ###   ########.fr	   */
/*																			*/
/* ************************************************************************** */

#ifndef INTERNAL_TYPES_H
# define INTERNAL_TYPES_H
# define C3D_BLOCK_SIZE 64
# include <stdint.h>
# include <stdbool.h>

typedef struct s_config
{
	const char	*no_wall_texture_path;
	const char	*so_wall_texture_path;
	const char	*we_wall_texture_path;
	const char	*ea_wall_texture_path;
	uint32_t	floor_color;
	uint32_t	ceiling_color;
	bool		floor_color_set;
	bool		ceiling_color_set;
}	t_config;

typedef struct s_coord
{
	uint32_t	x;
	uint32_t	y;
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

#endif /* !INTERNAL_TYPES_H */
