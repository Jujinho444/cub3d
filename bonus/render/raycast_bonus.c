/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   raycast_bonus.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jstrasse <jstrasse@student.42lausanne.ch>    +#+  +:+       +#+      */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/09 20:10:35 by jstrasse          #+#    #+#             */
/*   Updated: 2026/12/09 20:15:58 by jstrasse         ###   ########.ch       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d_bonus.h"

void	init_ray(t_ray *ray, t_player *player, int screen_x)
{
	ray->direction = get_ray_dir(player, screen_x);
	ray->current_cell = get_player_cell(player);
	ray->delta_dist = get_delta_dist(ray->direction);
	init_step_and_side(ray, player->position);
}

void	find_wall(t_ray *ray, char **map_grid)
{
	int	wall_hit;

	wall_hit = 0;
	while (wall_hit == 0)
	{
		if (ray->side_dist.x < ray->side_dist.y)
		{
			ray->side_dist.x += ray->delta_dist.x;
			ray->current_cell.x += ray->step.x;
			ray->hit_axis = AXIS_X;
		}
		else
		{
			ray->side_dist.y += ray->delta_dist.y;
			ray->current_cell.y += ray->step.y;
			ray->hit_axis = AXIS_Y;
		}
		if (!is_walkable(map_grid[ray->current_cell.y][ray->current_cell.x]))
			wall_hit = 1;
	}
}

void	compute_wall_hit(t_ray *ray, t_player *player)
{
	double	impact;

	if (ray->hit_axis == AXIS_X)
	{
		ray->perp_wall_dist = ray->side_dist.x - ray->delta_dist.x;
		impact = player->position.y + ray->perp_wall_dist * ray->direction.y;
		if (ray->step.x == 1)
			ray->wall_side = EAST;
		else
			ray->wall_side = WEST;
	}
	else
	{
		ray->perp_wall_dist = ray->side_dist.y - ray->delta_dist.y;
		impact = player->position.x + ray->perp_wall_dist * ray->direction.x;
		if (ray->step.y == 1)
			ray->wall_side = SOUTH;
		else
			ray->wall_side = NORTH;
	}
	ray->wall_hit_x = impact - floor(impact);
}

t_ray	cast_ray(t_game *game, int screen_x)
{
	t_ray	ray;

	init_ray(&ray, &game->player, screen_x);
	find_wall(&ray, game->scene.map.grid);
	compute_wall_hit(&ray, &game->player);
	return (ray);
}

void	raycast_screen(t_game *game)
{
	t_ray		ray;
	t_column	col;
	int			x;

	x = 0;
	while (x < WIN_WIDTH)
	{
		ray = cast_ray(game, x);
		game->z_buffer[x] = ray.perp_wall_dist;
		if (!game->show_full_map)
		{
			init_column(&col, &ray, game);
			draw_column(game, &col, x);
		}
		x++;
	}
}
