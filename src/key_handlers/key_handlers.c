/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   key_handlers.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: srodrigo <srodrigo@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/08/27 18:54:01 by srodrigo          #+#    #+#             */
/*   Updated: 2024/08/29 19:02:48 by srodrigo         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <math.h>
#include <X11/keysym.h>
#include "../internal_types.h"
#include "../key_handlers.h"
#include "../utils.h"
#include "../../minilibx-linux/mlx.h"

int	ft_keypress_handler(int key, void *param)
{
	t_hook_params		*hp;

	hp = (t_hook_params *) param;
	if (key == XK_Escape)
		mlx_loop_end(hp->mlx);
	else if (key == XK_w)
		hp->key_is_down |= KEY_MASK_W;
	else if (key == XK_a)
		hp->key_is_down |= KEY_MASK_A;
	else if (key == XK_s)
		hp->key_is_down |= KEY_MASK_S;
	else if (key == XK_d)
		hp->key_is_down |= KEY_MASK_D;
	else if (key == XK_Left)
		hp->key_is_down |= KEY_MASK_LEFT;
	else if (key == XK_Right)
		hp->key_is_down |= KEY_MASK_RIGHT;
	return (0);
}

int	ft_keyrelease_handler(int key, void *param)
{
	t_hook_params		*hp;

	hp = (t_hook_params *) param;
	if (key == XK_w)
		hp->key_is_down &= ~KEY_MASK_W;
	else if (key == XK_a)
		hp->key_is_down &= ~KEY_MASK_A;
	else if (key == XK_s)
		hp->key_is_down &= ~KEY_MASK_S;
	else if (key == XK_d)
		hp->key_is_down &= ~KEY_MASK_D;
	else if (key == XK_Left)
		hp->key_is_down &= ~KEY_MASK_LEFT;
	else if (key == XK_Right)
		hp->key_is_down &= ~KEY_MASK_RIGHT;
	return (0);
}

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
	t_hook_params		*hp;
	const float			degrees = 5;

	hp = (t_hook_params *) param;
	if (key == XK_Left)
		hp->player.rad -= ft_to_radians(degrees);
	else if (key == XK_Right)
		hp->player.rad += ft_to_radians(degrees);
	return (0);
}

int	ft_translation(int key, void *param)
{
	t_hook_params	*hp;
	float			rad;
	t_coord			new_pos;
	const float		move_offset = 0.2;

	hp = (t_hook_params *) param;
	if (key == XK_w)
		rad = hp->player.rad;
	else if (key == XK_d)
		rad = hp->player.rad + ft_to_radians(90);
	else if (key == XK_s)
		rad = hp->player.rad + ft_to_radians(180);
	else if (key == XK_a)
		rad = hp->player.rad + ft_to_radians(270);
	new_pos.x = hp->player.position.x + move_offset * cosf (rad);
	new_pos.y = hp->player.position.y + move_offset * sinf (rad);
	if (hp->map->mapv[(int) new_pos.y][(int) new_pos.x] != '1')
	{
		hp->player.position.x = new_pos.x;
		hp->player.position.y = new_pos.y;
	}
	return (0);
}
