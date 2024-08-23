/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   file_parser_map_util.c                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: algarrig <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/08/22 21:13:41 by algarrig          #+#    #+#             */
/*   Updated: 2024/08/23 12:15:55 by algarrig         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <stdbool.h>
#include <stdlib.h>
#include "../ft.h"
#include "../internal_types.h"

bool	ft_map_is_valid(t_map *map)
{
	const char	**iter;
	size_t		len;

	iter = map->mapv;
	len = ft_strlen(*iter++);
	while (*iter)
		if (ft_strlen(*iter++) != len)
			return (false);
	return (true);
}

static size_t	tf_get_w(t_list *lst)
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
	return (maxlen);
}

const char	**ft_extract_map(t_list *lst)
{
	char	**v;
	size_t	membs;
	size_t	i;
	size_t	buff_size;

	membs = ft_lstsize(lst);
	buff_size = tf_get_w(lst);
	v = ft_calloc(membs + 1, sizeof(*v));
	i = 0;
	while (i < membs)
	{
		v[i] = malloc(buff_size);
		v[i][buff_size - 1] = '\0';
		ft_memset(v[i], ' ', buff_size - 1);
		ft_memcpy(v[i], lst->data, ft_strlen(lst->data) - 1);
		++i;
		lst = lst->next;
	}
	return ((const char **)v);
}
