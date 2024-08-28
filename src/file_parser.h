/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   file_parser.h                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: algarrig <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/08/20 12:27:03 by algarrig          #+#    #+#             */
/*   Updated: 2024/08/28 22:30:12 by algarrig         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef FILE_PARSER_H
# define FILE_PARSER_H
# include "internal_types.h"

int			ft_parse_file(const char *path, t_map *map, t_config *config);
t_player	ft_extract_player(const t_map *map);
void		*ft_create_wall_texture(void *mlx, t_config *config);

#endif /* !FILE_PARSER_H */
