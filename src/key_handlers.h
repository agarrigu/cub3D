/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   key_handlers.h                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: srodrigo <srodrigo@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/08/27 18:58:11 by srodrigo          #+#    #+#             */
/*   Updated: 2024/08/29 19:08:22 by srodrigo         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef KEY_HANDLERS_H
# define KEY_HANDLERS_H
# define KEY_MASK_W 0x01
# define KEY_MASK_A 0x02
# define KEY_MASK_S 0x04
# define KEY_MASK_D 0x08
# define KEY_MASK_LEFT 0x10
# define KEY_MASK_RIGHT 0x20
# define KEY_MASK_ESC 0x40

int	ft_key_handler(int key, void *param);
int	ft_keypress_handler(int key, void *param);
int	ft_keyrelease_handler(int key, void *param);
int	ft_rotation(int key, void *param);
int	ft_translation(int key, void *param);

#endif /* !KEY_HANDLERS_H */
