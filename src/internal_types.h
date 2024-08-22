/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   internal_types.h                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: algarrig <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/08/20 12:29:27 by algarrig          #+#    #+#             */
/*   Updated: 2024/08/22 16:41:28 by algarrig         ###   ########.fr       */
/*                                                                            */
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

typedef struct s_map
{
	uint32_t	w;
	uint32_t	h;
	const char	**mapv;
}	t_map;

#endif /* !INTERNAL_TYPES_H */
