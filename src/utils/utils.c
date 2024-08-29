/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: srodrigo <srodrigo@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/08/27 19:02:30 by srodrigo          #+#    #+#             */
/*   Updated: 2024/08/29 15:05:53 by algarrig         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <math.h>
#include <stdint.h>
#include <sys/time.h>
#include <unistd.h>

float	ft_to_radians(float degrees)
{
	return (degrees * M_PI / 180.0);
}

void	ft_msleep(uint32_t target_msec)
{
	struct timeval	start;
	struct timeval	curr;
	uint64_t		start_msec;
	uint64_t		curr_msec;

	gettimeofday(&start, NULL);
	start_msec = start.tv_sec * 1000 + start.tv_usec / 1000;
	curr_msec = start_msec;
	while (curr_msec - start_msec < target_msec)
	{
		gettimeofday(&curr, NULL);
		curr_msec = curr.tv_sec * 1000 + start.tv_usec / 1000;
	}
}
