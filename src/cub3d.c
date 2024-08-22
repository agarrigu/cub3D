/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cub3d.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: algarrig <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/08/20 13:49:29 by algarrig          #+#    #+#             */
/*   Updated: 2024/08/22 17:39:34 by algarrig         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cleaners.h"
#include "file_parser.h"
#include "ft.h"

static int	tf_loop(const t_map *map, const t_config *config)
{
	(void) map;
	(void) config;
	return (0);
}

int	main(int argc, char **argv)
{
	t_map		map;
	t_config	config;

	if (argc != 2)
		return (ft_putstr_fd("Error\nMust pass one .cub file as arg\n", 2), 1);
	ft_parse_file(argv[1], &map, &config);
	tf_loop(&map, &config);
	ft_clean_config(&config);
	return (0);
}
