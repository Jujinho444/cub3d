/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   map_view_bonus.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jstrasse <jstrasse@student.42lausanne.ch>    +#+  +:+       +#+      */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/11 15:14:13 by jstrasse          #+#    #+#             */
/*   Updated: 2026/12/11 15:14:13 by jstrasse         ###   ########.ch       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d_bonus.h"

t_vector	cell_to_px(t_map_view *view, t_vector position)
{
	return (vec_add(vec_scale(vec_subtract(position, view->center_cell),
				view->tile_size), view->center_px));
}

t_cell_range	get_visible_cells(t_map_view *view, t_map *map)
{
	t_cell_range	result;
	t_vector		semi_range;

	semi_range.x = (view->size_px.x / 2.0) / view->tile_size;
	semi_range.y = (view->size_px.y / 2.0) / view->tile_size;
	result.start.x = floor(view->center_cell.x - semi_range.x);
	result.start.y = floor(view->center_cell.y - semi_range.y);
	result.end.x = floor(view->center_cell.x + semi_range.x);
	result.end.y = floor(view->center_cell.y + semi_range.y);
	if (result.start.x < 0)
		result.start.x = 0;
	if (result.start.y < 0)
		result.start.y = 0;
	if (result.end.x > map->width + 1)
		result.end.x = map->width + 1;
	if (result.end.y > map->height + 1)
		result.end.y = map->height + 1;
	return (result);
}

void	fill_image(t_img *img, int color)
{
	int		x;
	int		y;

	y = 0;
	while (y < img->height)
	{
		x = 0;
		while (x < img->width)
		{
			put_pixel(img, x, y, color);
			x++;
		}
		y++;
	}
}

int	map_colors(char c)
{
	if (c == DOOR_CLOSED)
		return (MAP_DOOR_CLOSED_COLOR);
	if (c == DOOR_OPEN)
		return (MAP_DOOR_OPEN_COLOR);
	if (is_walkable(c))
		return (MAP_FLOOR_COLOR);
	if (c == '1')
		return (MAP_WALL_COLOR);
	if (c == ' ')
		return (MAP_VOID_COLOR);
	return (COLOR_UNSET);
}

t_vector	get_impact_position(t_vector pos, t_vector dir, double dist)
{
	t_vector	impact;

	impact = vec_add(pos, vec_scale(dir, dist));
	return (impact);
}
