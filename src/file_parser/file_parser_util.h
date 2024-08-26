/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   file_parser_util.h                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: algarrig <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/08/20 17:47:29 by algarrig          #+#    #+#             */
/*   Updated: 2024/08/26 19:15:07 by algarrig         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef FILE_PARSER_UTIL_H
# define FILE_PARSER_UTIL_H
# include <stdint.h>
# include <stdbool.h>
# include "../ft.h"
# include "../internal_types.h"

/* for file_parser */
bool		ft_map_one_play(const t_map *map);
bool		ft_map_valid_chars(const t_map *map);
bool		ft_map_valid_layout(const t_map *map);
const char	**ft_extract_map(t_list *lst, uint32_t *w, uint32_t *h);
int			ft_extract_config(t_config *config, const char *line);

/* for file_parser_map_util */
bool		ft_is_valid_surround(const char **v, int i, int j, int (*is)(int));
int			ft_iscardir(int c);
int			ft_isedge(int c);

#endif /* !FILE_PARSER_UTIL_H */
