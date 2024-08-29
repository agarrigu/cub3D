/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   key_handlers.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: srodrigo <srodrigo@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/08/27 18:54:01 by srodrigo          #+#    #+#             */
/*   Updated: 2024/08/28 19:20:40 by srodrigo         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <math.h>
#include <X11/keysym.h>
#include "../internal_types.h"
#include "../cleaners.h"
#include "../key_handlers.h"
#include "../utils.h"
#include "../../minilibx-linux/mlx.h"

int	ft_key_handler(int key, void *param)
{
	if (key == XK_Escape)
		mlx_loop_end(((t_hook_params *) param)->mlx);
	else if (key == XK_Left || key == XK_Right)
		ft_rotation(key, param);
	else if (key == XK_w || key == XK_s
		|| key == XK_a || key == XK_d)
		ft_translation(key, param);
	return (0);
}

int	ft_rotation(int key, void *param)
{
	t_hook_params	*hp;

	hp = (t_hook_params *) param;
	if (key == XK_Left)
		hp->player.rad -= ft_to_radians(5);
	else if (key == XK_Right)
		hp->player.rad += ft_to_radians(5);
	return (0);
}

int	ft_translation(int key, void *param)
{
	t_hook_params	*hp;
	float			rad;

	hp = (t_hook_params *) param;
	if (key == XK_w)
		rad = hp->player.rad;
	else if (key == XK_d)
		rad = hp->player.rad + ft_to_radians(90);
	else if (key == XK_s)
		rad = hp->player.rad + ft_to_radians(180);
	else if (key == XK_a)
		rad = hp->player.rad + ft_to_radians(270);
	hp->player.position.x += 0.2 * cosf (rad);
	hp->player.position.y += 0.2 * sinf (rad);
	return (0);
}
