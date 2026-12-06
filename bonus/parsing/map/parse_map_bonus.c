/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse_map_bonus.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jstrasse <jstrasse@student.42lausanne.ch>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/29 19:16:17 by jstrasse          #+#    #+#             */
/*   Updated: 2026/11/29 19:16:17 by jstrasse         ###   ########.ch       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d_bonus.h"

int	get_map_size(char **lines, int start, t_map *map)
{
	int	width;
	int	height;

	height = 0;
	while (lines[start])
	{
		if (is_blank_line(lines[start])
			&& (lines[start + 1] && !is_blank_line(lines[start + 1])))
			return (print_error("Incorrect map, empty line inside map"));
		width = line_length(lines[start]);
		if (width > map->width)
			map->width = width;
		if (!is_blank_line(lines[start]))
			height++;
		start++;
	}
	map->height = height;
	return (1);
}

char	*create_padded_row(int width)
{
	char	*row;
	int		i;

	i = 0;
	row = malloc(sizeof(char) * (width + 3));
	if (!row)
	{
		system_error("malloc");
		return (NULL);
	}
	while (i < width + 2)
	{
		row[i] = ' ';
		i++;
	}
	row[i] = '\0';
	return (row);
}

int	build_map_grid(char **lines, int start, t_map *map)
{
	char	**grid;
	char	*src;
	int		i;

	i = 0;
	grid = ft_calloc(map->height + 3, sizeof(char *));
	if (!grid)
		return (system_error("malloc"));
	while (i < map->height + 2)
	{
		grid[i] = create_padded_row(map->width);
		if (!grid[i])
		{
			free_char_tab(grid);
			return (0);
		}
		if (i >= 1 && i <= map->height)
		{
			src = lines[start + i - 1];
			ft_memcpy(grid[i] + 1, src, line_length(src));
		}
		i++;
	}
	map->grid = grid;
	return (1);
}

int	is_map_line(char *line)
{
	int	i;

	i = 0;
	if (is_blank_line(line))
		return (0);
	while (line[i] && line[i] != '\n')
	{
		if (!is_valid_map_char(line[i]))
			return (0);
		i++;
	}
	return (1);
}
