/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: srodrigo <srodrigo@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/08/27 19:02:30 by srodrigo          #+#    #+#             */
/*   Updated: 2024/08/29 19:09:23 by srodrigo         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <math.h>
#include <stdint.h>
#include <sys/time.h>
#include <unistd.h>
#include "../internal_types.h"
#include "../key_handlers.h"


float	ft_to_radians(float degrees)
{
	return (degrees * M_PI / 180.0);
}

void	ft_usleep(uint32_t target_usec)
{
	struct timeval	tim;
	uint64_t		start_usec;
	uint64_t		curr_usec;

	gettimeofday(&tim, NULL);
	start_usec = tim.tv_sec * 1e6 + tim.tv_usec;
	curr_usec = start_usec;
	while (curr_usec - start_usec < target_usec)
	{
		gettimeofday(&tim, NULL);
		curr_usec = tim.tv_sec * 1e6 + tim.tv_usec;
	}
}

void	ft_update_state(t_hook_params *hp)
{
	(void) (hp->key_is_down & KEY_MASK_RIGHT && ft_key_handler(XK_Right, hp));
	(void) (hp->key_is_down & KEY_MASK_LEFT && ft_key_handler(XK_Left, hp));
	(void) (hp->key_is_down & KEY_MASK_W && ft_key_handler(XK_w, hp));
	(void) (hp->key_is_down & KEY_MASK_A && ft_key_handler(XK_a, hp));
	(void) (hp->key_is_down & KEY_MASK_S && ft_key_handler(XK_s, hp));
	(void) (hp->key_is_down & KEY_MASK_D && ft_key_handler(XK_d, hp));
}
