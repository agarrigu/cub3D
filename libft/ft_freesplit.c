/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_freesplit.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: algarrig <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/02/29 13:18:23 by algarrig          #+#    #+#             */
/*   Updated: 2024/08/23 19:17:42 by algarrig         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <stdlib.h>

void	ft_freesplit(char **split)
{
	char	**iter;
	char	*s;

	iter = split;
	if (!iter)
		return ;
	while (*iter)
	{
		s = *iter;
		free(s);
		s = NULL;
		++iter;
	}
	free(split);
	split = NULL;
}
