/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   clean_config.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: algarrig <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/08/20 21:33:52 by algarrig          #+#    #+#             */
/*   Updated: 2024/08/22 17:26:37 by algarrig         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <stdlib.h>
#include "../internal_types.h"

void	ft_clean_config(t_config *config)
{
	free((void *)config->no_wall_texture_path);
	free((void *)config->so_wall_texture_path);
	free((void *)config->ea_wall_texture_path);
	free((void *)config->we_wall_texture_path);
	config->no_wall_texture_path = NULL;
	config->so_wall_texture_path = NULL;
	config->ea_wall_texture_path = NULL;
	config->we_wall_texture_path = NULL;
}
