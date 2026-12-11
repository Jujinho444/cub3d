/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   door_bonus.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jstrasse <jstrasse@student.42lausanne.ch>    +#+  +:+       +#+      */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/11 15:13:40 by jstrasse          #+#    #+#             */
/*   Updated: 2026/12/11 15:13:46 by jstrasse         ###   ########.ch       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d_bonus.h"

static int	is_door_framed(char **grid, int y, int x)
{
	if (grid[y - 1][x] == '1')
	{
		if (grid[y + 1][x] == '1')
			return (1);
	}
	if (grid[y][x - 1] == '1')
	{
		if (grid[y][x + 1] == '1')
			return (1);
	}
	return (0);
}

int	check_doors(t_scene *scene)
{
	int	y;
	int	x;

	y = 0;
	while (scene->map.grid[y])
	{
		x = 0;
		while (scene->map.grid[y][x])
		{
			if (scene->map.grid[y][x] == DOOR_CLOSED)
			{
				if (scene->texture_path[DOOR] == NULL)
					return (print_error("Door has no texture path"));
				if (!is_door_framed(scene->map.grid, y, x))
					return (print_error("Door is not framed by walls"));
			}
			x++;
		}
		y++;
	}
	return (1);
}

void	activate_door(t_game *game)
{
	t_vector	target;
	t_point		target_cell;
	t_point		player_cell;
	char		*cell;
	int			player_on_door;

	player_on_door = 0;
	target = vec_add(game->player.position,
			vec_scale(game->player.direction, DOOR_REACH));
	target_cell.x = (int)target.x;
	target_cell.y = (int)target.y;
	player_cell = get_player_cell(&game->player);
	if (target_cell.x == player_cell.x && target_cell.y == player_cell.y)
		player_on_door = 1;
	cell = &game->scene.map.grid[target_cell.y][target_cell.x];
	if (*cell == DOOR_CLOSED)
		*cell = DOOR_OPEN;
	else if (*cell == DOOR_OPEN && !player_on_door)
		*cell = DOOR_CLOSED;
}
