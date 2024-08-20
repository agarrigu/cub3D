/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   file_parser_util.h                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: algarrig <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/08/20 17:47:29 by algarrig          #+#    #+#             */
/*   Updated: 2024/08/20 17:50:18 by algarrig         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <stdint.h>
#include "internal_types.h"

int	ft_extract_texture_path(const char *s, const char **config_member);
int	ft_extract_rgb(const char *s, uint8_t *r, uint8_t *g, uint8_t *b);
int	ft_extract_config(t_config *config, const char *line);
