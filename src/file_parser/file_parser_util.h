/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   file_parser_util.h                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: algarrig <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/08/20 17:47:29 by algarrig          #+#    #+#             */
/*   Updated: 2024/08/22 17:27:44 by algarrig         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef FILE_PARSER_UTIL_H
# define FILE_PARSER_UTIL_H
# include <stdint.h>
# include "../internal_types.h"

int	ft_extract_config(t_config *config, const char *line);

#endif /* !FILE_PARSER_UTIL_H */
