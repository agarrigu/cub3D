/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   file_parser.h                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: algarrig <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/08/20 12:27:03 by algarrig          #+#    #+#             */
/*   Updated: 2024/08/20 15:56:20 by algarrig         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef FILE_PARSER_H
# define FILE_PARSER_H
# include "internal_types.h"
# define BUFF_SIZE 4096

int	ft_parse_file(const char *path, t_map *map, t_config *config);

#endif /* !FILE_PARSER_H */
