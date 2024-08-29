/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils.h                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: srodrigo <srodrigo@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/08/27 19:06:27 by srodrigo          #+#    #+#             */
/*   Updated: 2024/08/29 17:15:01 by algarrig         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef UTILS_H
# define UTILS_H
# include "internal_types.h"

float	ft_to_radians(float degrees);
void	ft_usleep(uint32_t target_usec);
void	ft_update_state(t_hook_params *hp);

#endif /* !UTILS_H */
