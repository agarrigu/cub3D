/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_strspn.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: algarrig <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/08/26 16:54:08 by algarrig          #+#    #+#             */
/*   Updated: 2024/08/26 18:58:11 by algarrig         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft.h"
#include <stdint.h>

size_t	ft_strspn(const char *s, const char *accept)
{
	uint8_t	table[256];
	uint8_t	*it;

	if (!s || !accept || accept[0] == '\0')
		return (0);
	ft_memset(table, 0, 256);
	it = (uint8_t *)accept;
	while (*it)
		table[*it++] = 1;
	it = (uint8_t *)s;
	while (*it)
	{
		if (table[*it] == 0)
			break ;
		++it;
	}
	return (it - (uint8_t *)s);
}
