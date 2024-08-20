/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   internal_types.h                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: algarrig <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/08/20 12:29:27 by algarrig          #+#    #+#             */
/*   Updated: 2024/08/20 15:55:43 by algarrig         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef INTERNAL_TYPES_H
# define INTERNAL_TYPES_H
# include <stdint.h>

typedef struct s_config
{
	const char	*no_wall_texture_path;
	const char	*so_wall_texture_path;
	const char	*we_wall_texture_path;
	const char	*ea_wall_texture_path;
	uint8_t		floor_r;
	uint8_t		floor_g;
	uint8_t		floor_b;
	uint8_t		ceiling_r;
	uint8_t		ceiling_g;
	uint8_t		ceiling_b;
}	t_config;

typedef struct s_map
{
	uint32_t	w;
	uint32_t	h;
	const char	**mapv;
}	t_map;

#endif /* !INTERNAL_TYPES_H */
