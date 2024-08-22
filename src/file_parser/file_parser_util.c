/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   file_parser_util.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: algarrig <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/08/20 17:46:51 by algarrig          #+#    #+#             */
/*   Updated: 2024/08/22 17:27:37 by algarrig         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <stdint.h>
#include <stdlib.h>
#include "../ft.h"
#include "../internal_types.h"

static const char	*tf_notstrchr(const char *s, int (*f)(int))
{
	while (*s && (*f)(*s))
		++s;
	return (s);
}

static int	tf_extrct_texture_path(const char *s, const char **config_member)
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

static int	tf_extract_color(const char **s, uint32_t *rgb, int shift)
{
	char		*colorvalue;
	size_t		len;
	const char	*it;
	int			n;

	it = tf_notstrchr(*s, &ft_isdigit);
	len = it - *s;
	if (len > 3 || !len)
		return (-1);
	colorvalue = ft_strndup(*s, len);
	n = ft_atoi(colorvalue);
	free(colorvalue);
	if (n > 255 || n < 0)
		return (-1);
	*rgb |= n << shift;
	*s += len;
	return (0);
}

static int	tf_extrct_rgb(const char *s, uint32_t *rgb)
{
	s = tf_notstrchr(s, &ft_isspace);
	if (-1 == tf_extract_color(&s, rgb, 16))
		return (-1);
	s = tf_notstrchr(s, &ft_isspace);
	if (*s++ != ',')
		return (-1);
	s = tf_notstrchr(s, &ft_isspace);
	if (-1 == tf_extract_color(&s, rgb, 8))
		return (-1);
	s = tf_notstrchr(s, &ft_isspace);
	if (*s++ != ',')
		return (-1);
	s = tf_notstrchr(s, &ft_isspace);
	if (-1 == tf_extract_color(&s, rgb, 0))
		return (-1);
	s = tf_notstrchr(s, &ft_isspace);
	if (*s && ft_isblank(*s))
		return (-1);
	return (0);
}

int	ft_extract_config(t_config *config, const char *line)
{
	if (0 == ft_strncmp("NO", line, 2) && !config->no_wall_texture_path
		&& 0 == tf_extrct_texture_path(line + 3, &config->no_wall_texture_path))
		return (0);
	else if (0 == ft_strncmp("SO", line, 2) && !config->so_wall_texture_path
		&& 0 == tf_extrct_texture_path(line + 3, &config->so_wall_texture_path))
		return (0);
	else if (0 == ft_strncmp("EA", line, 2) && !config->ea_wall_texture_path
		&& 0 == tf_extrct_texture_path(line + 3, &config->ea_wall_texture_path))
		return (0);
	else if (0 == ft_strncmp("WE", line, 2) && !config->we_wall_texture_path
		&& 0 == tf_extrct_texture_path(line + 3, &config->we_wall_texture_path))
		return (0);
	else if (0 == ft_strncmp("F", line, 1) && !config->floor_color_set
		&& 0 == tf_extrct_rgb(line + 2, &config->floor_color))
	{
		config->floor_color_set = true;
		return (0);
	}
	else if (0 == ft_strncmp("C", line, 1) && !config->ceiling_color_set
		&& 0 == tf_extrct_rgb(line + 2, &config->ceiling_color))
	{
		config->ceiling_color_set = true;
		return (0);
	}
	return (-1);
}
