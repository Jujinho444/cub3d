/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   minimap_bonus.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jstrasse <jstrasse@student.42lausanne.ch>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/03 11:56:31 by jstrasse          #+#    #+#             */
/*   Updated: 2026/12/03 12:19:18 by jstrasse         ###   ########.ch       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d_bonus.h"

static int	minimap_colors(char c)
{
	if (is_walkable(c))
		return (MINIMAP_FLOOR);
	if (c == '1')
		return (MINIMAP_WALL);
	if (c == ' ')
		return (MINIMAP_VOID);
	return (COLOR_UNSET);
}

static t_vector	get_impact_position(t_vector pos, t_vector dir, double dist)
{
	t_vector	impact;

	impact = vec_add(pos, vec_scale(dir, dist));
	return (impact);
}

void	draw_minimap_fov(t_game *game)
{
	t_vector	ray_dir;
	t_vector	impact_px;
	t_vector	position_px;
	int			screen_x;
	int			i;

	i = 0;
	position_px = vec_scale(game->player.position, MINIMAP_TILE);
	while (i < MINIMAP_FOV_RAYS)
	{
		screen_x = i * (WIN_WIDTH - 1) / (MINIMAP_FOV_RAYS - 1);
		ray_dir = get_ray_dir(&game->player, screen_x);
		impact_px = vec_scale(get_impact_position(game->player.position,
			ray_dir, game->z_buffer[screen_x]), MINIMAP_TILE);
		draw_segment(&game->mlx.frame_buffer,
			position_px, impact_px, MINIMAP_FOV_COLOR);
		i++;
	}
}

void	draw_minimap_grid(t_game *game)
{
	char	**grid;
	t_img	*img;
	t_point	pixel;
	int		x;
	int		y;

	y = 0;
	grid = game->scene.map.grid;
	img = &game->mlx.frame_buffer;
	while (grid[y])
	{
		x = 0;
		while (grid[y][x])
		{
			pixel.x = x * MINIMAP_TILE;
			pixel.y = y * MINIMAP_TILE;
			draw_square(img, pixel, MINIMAP_TILE, minimap_colors(grid[y][x]));
			x++;
		}
		y++;
	}
}

void	draw_minimap_player(t_game *game)
{
	t_point	pixel;
	t_img	*img;

	img = &game->mlx.frame_buffer;
	pixel.x = (game->player.position.x * MINIMAP_TILE)
		- (MINIMAP_PLAYER_SIZE / 2);
	pixel.y = (game->player.position.y * MINIMAP_TILE)
		- (MINIMAP_PLAYER_SIZE / 2);
	draw_square(img, pixel, MINIMAP_PLAYER_SIZE, MINIMAP_PLAYER);
}

void	draw_minimap(t_game *game)
{
	draw_minimap_grid(game);
	draw_minimap_fov(game);
	draw_minimap_player(game);
}
