/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   file_parser_util.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: algarrig <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/08/20 17:46:51 by algarrig          #+#    #+#             */
/*   Updated: 2024/08/20 18:54:23 by algarrig         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <stdint.h>
#include <stdlib.h>
#include "ft.h"
#include "internal_types.h"

static const char	*tf_notstrchr(const char *s, int (*f)(int))
{
	while (*s && (*f)(*s))
		++s;
	return (s);
}

int	ft_extract_texture_path(const char *s, const char **config_member)
{
	const char	*texture_path;
	const char	*it;

	texture_path = NULL;
	while (*s && ft_isspace(*s))
		++s;
	it = s;
	while (*it && ft_isgraph(*it))
		++it;
	texture_path = ft_strndup(s, it - s);
	if (!texture_path || (!*texture_path && (free((void *)texture_path), 42)))
		return (-1);
	*config_member = texture_path;
	return (0);
}

static int	tf_extract_color(const char **s, uint8_t *color)
{
	char		*colorvalue;
	const char	*it;
	int			n;
	size_t		len;

	it = tf_notstrchr(it, &ft_isdigit);
	len = it - *s;
	if (len > 3 || !len)
		return (-1);
	colorvalue = ft_strndup(*s, len);
	n = ft_atoi(colorvalue);
	free(colorvalue);
	if (n > 255 || n < 0)
		return (-1);
	*color = n;
	*s += len;
	return (0);
}

int	ft_extract_rgb(const char *s, uint8_t *r, uint8_t *g, uint8_t *b)
{
	s = tf_notstrchr(s, &ft_isspace);
	if (-1 == tf_extract_color(&s, r))
		return (-1);
	s = tf_notstrchr(s, &ft_isspace);
	if (*s++ != ',')
		return (-1);
	s = tf_notstrchr(s, &ft_isspace);
	if (-1 == tf_extract_color(&s, g))
		return (-1);
	s = tf_notstrchr(s, &ft_isspace);
	if (*s++ != ',')
		return (-1);
	s = tf_notstrchr(s, &ft_isspace);
	if (-1 == tf_extract_color(&s, g))
		return (-1);
	s = tf_notstrchr(s, &ft_isspace);
	if (*s && ft_isblank(*s))
		return (-1);
	return (0);
}

int	ft_extract_config(t_config *config, const char *line)
{
	if (0 == ft_strncmp("NO", line, 2) && !config->no_wall_texture_path
		&& ft_extract_texture_path(line + 3, &config->no_wall_texture_path))
		return (0);
	else if (0 == ft_strncmp("SO", line, 2) && !config->so_wall_texture_path
		&& ft_extract_texture_path(line + 3, &config->so_wall_texture_path))
		return (0);
	else if (0 == ft_strncmp("EA", line, 2) && !config->ea_wall_texture_path
		&& ft_extract_texture_path(line + 3, &config->ea_wall_texture_path))
		return (0);
	else if (0 == ft_strncmp("WE", line, 2) && !config->we_wall_texture_path
		&& ft_extract_texture_path(line + 3, &config->we_wall_texture_path))
		return (0);
	else if (0 == ft_strncmp("F", line, 1) && !config->floor_r
		&& ft_extract_rgb(line + 2,
			&config->floor_r, &config->floor_g, &config->floor_b))
		return (0);
	else if (0 == ft_strncmp("C", line, 1) && !config->ceiling_r
		&& ft_extract_rgb(line + 2,
			&config->floor_r, &config->floor_g, &config->floor_b))
		return (0);
	else
		return (-1);
}
