/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   file_parser_map_util.c                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: algarrig <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/08/22 21:13:41 by algarrig          #+#    #+#             */
/*   Updated: 2024/08/26 19:12:36 by algarrig         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <stdbool.h>
#include <stdlib.h>
#include "../ft.h"
#include "file_parser_util.h"
#include "../internal_types.h"

bool	ft_map_valid_layout(const t_map *map)
{
	uint32_t	i;
	uint32_t	j;

	i = 1;
	while (i < map->h - 1)
	{
		j = 1;
		while (j < map->w - 1)
		{
			if (map->mapv[i][j] == 0x20
				&& !ft_is_valid_surround(map->mapv, i, j, &ft_isedge))
				return (false);
			++j;
		}
		++i;
	}
	return (true);
}

bool	ft_map_valid_chars(const t_map *map)
{
	uint32_t	i;

	if (!ft_stronly(*map->mapv, "1 ")
		|| !ft_stronly(map->mapv[map->h - 1], "1 "))
		return (false);
	i = 1;
	while (i < map->h - 1)
	{
		if (!ft_isedge(map->mapv[i][0]) || !ft_isedge(map->mapv[i][map->w - 1])
			|| !ft_stronly(map->mapv[i], "NSEW 01"))
			return (false);
		++i;
	}
	return (true);
}

bool	ft_map_one_play(const t_map *map)
{
	uint32_t	i;
	uint32_t	j;
	bool		found_player;

	i = 0;
	found_player = false;
	while (i < map->h)
	{
		j = 0;
		while (j < map->w)
		{
			if (found_player && ft_iscardir(map->mapv[i][j]))
				return (false);
			if (ft_iscardir(map->mapv[i][j]) && !found_player)
				found_player = true;
			++j;
		}
		++i;
	}
	return (found_player);
}

size_t	ft_get_w(t_list *lst)
{
	size_t	len;
	size_t	maxlen;

	maxlen = 0;
	while (lst)
	{
		len = ft_strlen(lst->data);
		if (len > maxlen)
			maxlen = len;
		lst = lst->next;
	}
	return (maxlen - 1);
}

const char	**ft_extract_map(t_list *lst, uint32_t *w, uint32_t *h)
{
	char	**v;
	size_t	i;

	*h = ft_lstsize(lst);
	*w = ft_get_w(lst);
	v = ft_calloc(*h + 1, sizeof(*v));
	i = 0;
	while (i < *h)
	{
		v[i] = malloc(*w + 1);
		v[i][*w] = '\0';
		ft_memset(v[i], ' ', *w);
		ft_memcpy(v[i], lst->data, ft_strlen(lst->data) - 1);
		++i;
		lst = lst->next;
	}
	return ((const char **)v);
}
