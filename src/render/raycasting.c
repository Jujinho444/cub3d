/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   raycasting.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aganz <aganz@student.42lausanne.ch>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/05 16:17:47 by aganz             #+#    #+#             */
/*   Updated: 2026/12/05 18:04:22 by aganz            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

void	init_ray(t_game *game, t_ray *ray, int x)
{
	double	camera_x;

	camera_x = 2.0 * x / WIN_WIDTH - 1;
	ray->ray_dir = vec_add(game->player.direction,
			vec_scale(game->player.camera_plane, camera_x));
	ray->current_position.x = (int)game->player.position.x;
	ray->current_position.y = (int)game->player.position.y;
	if (ray->ray_dir.x == 0)
		ray->delta_dist.x = 1e30;
	else
		ray->delta_dist.x = fabs(1 / ray->ray_dir.x);
	if (ray->ray_dir.y == 0)
		ray->delta_dist.y = 1e30;
	else
		ray->delta_dist.y = fabs(1 / ray->ray_dir.y);
}

void	init_step(t_game *game, t_ray *ray)
{
	if (ray->ray_dir.x < 0)
	{
		ray->step.x = -1;
		ray->side_dist.x = (game->player.position.x - ray->current_position.x)
			* ray->delta_dist.x;
	}
	else
	{
		ray->step.x = 1;
		ray->side_dist.x = (ray->current_position.x + 1
				- game->player.position.x) * ray->delta_dist.x;
	}
	if (ray->ray_dir.y < 0)
	{
		ray->step.y = -1;
		ray->side_dist.y = (game->player.position.y - ray->current_position.y)
			* ray->delta_dist.y;
	}
	else
	{
		ray->step.y = 1;
		ray->side_dist.y = (ray->current_position.y + 1
				- game->player.position.y) * ray->delta_dist.y;
	}
}

void	perform_dda(t_game *game, t_ray *ray)
{
	char	**grid;

	grid = game->scene.map.grid;
	while (grid[ray->current_position.y][ray->current_position.x] != '1')
	{
		if (ray->side_dist.x < ray->side_dist.y)
		{
			ray->side_dist.x += ray->delta_dist.x;
			ray->current_position.x += ray->step.x;
			ray->last_axis = 0;
		}
		else
		{
			ray->side_dist.y += ray->delta_dist.y;
			ray->current_position.y += ray->step.y;
			ray->last_axis = 1;
		}
	}
}

void	set_wall_hit(t_ray *ray)
{
	if (ray->last_axis == 0)
	{
		ray->distance_to_wall = ray->side_dist.x - ray->delta_dist.x;
		if (ray->step.x == 1)
			ray->wall = EAST;
		else
			ray->wall = WEST;
	}
	else
	{
		ray->distance_to_wall = ray->side_dist.y - ray->delta_dist.y;
		if (ray->step.y == 1)
			ray->wall = SOUTH;
		else
			ray->wall = NORTH;
	}
}

void	compute_wall(t_ray *ray)
{
	ray->line_height = (int)(WIN_HEIGHT / ray->distance_to_wall);
	ray->draw_start = WIN_HEIGHT / 2 - ray->line_height / 2;
	if (ray->draw_start < 0)
		ray->draw_start = 0;
	ray->draw_end = WIN_HEIGHT / 2 + ray->line_height / 2;
	if (ray->draw_end >= WIN_HEIGHT)
		ray->draw_end = WIN_HEIGHT - 1;
}
