/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   file_parser_map_util_util.c                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: algarrig <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/08/26 19:12:33 by algarrig          #+#    #+#             */
/*   Updated: 2024/08/26 19:13:37 by algarrig         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <stdbool.h>

int	ft_isedge(int c)
{
	return (c == 0x20 || c == '1');
}

int	ft_iscardir(int c)
{
	return (c == 'N' || c == 'W' || c == 'E' || c == 'S');
}

bool	ft_is_valid_surround(const char **v, int i, int j, int (*is)(int))
{
	return ((*is)(v[i + 1][j]) && (*is)(v[i - 1][j])
			&& (*is)(v[i][j + 1]) && (*is)(v[i][j - 1]));
}
