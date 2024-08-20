/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   file_parser.h                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: algarrig <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/08/20 12:27:03 by algarrig          #+#    #+#             */
/*   Updated: 2024/08/20 17:48:23 by algarrig         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef FILE_PARSER_H
# define FILE_PARSER_H
# include "internal_types.h"

int	ft_parse_file(const char *path, t_map *map, t_config *config);

#endif /* !FILE_PARSER_H */
