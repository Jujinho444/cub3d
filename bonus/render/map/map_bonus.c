/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   map_bonus.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jstrasse <jstrasse@student.42lausanne.ch>    +#+  +:+       +#+      */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/09 20:22:03 by jstrasse          #+#    #+#             */
/*   Updated: 2026/12/09 20:22:16 by jstrasse         ###   ########.ch       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d_bonus.h"

void	draw_map_fov(t_game *game, t_map_view *view)
{
	t_vector	ray_dir;
	t_vector	impact_px;
	t_vector	position_px;
	int			screen_x;
	int			i;

	i = 0;
	position_px = cell_to_px(view, game->player.position);
	while (i < MAP_FOV_RAYS)
	{
		screen_x = i * (WIN_WIDTH - 1) / (MAP_FOV_RAYS - 1);
		ray_dir = get_ray_dir(&game->player, screen_x);
		impact_px = cell_to_px(view, get_impact_position(game->player.position,
					ray_dir, game->z_buffer[screen_x]));
		draw_segment(view->img,
			position_px, impact_px, MAP_FOV_COLOR);
		i++;
	}
}

void	draw_map_grid(t_game *game, t_map_view *view)
{
	t_vector		pixel;
	t_cell_range	range;
	int				x;
	int				y;

	range = get_visible_cells(view, &game->scene.map);
	y = range.start.y;
	while (y <= range.end.y)
	{
		x = range.start.x;
		while (x <= range.end.x)
		{
			pixel = cell_to_px(view, vec_new(x, y));
			draw_square(view->img, pixel, view->tile_size,
				map_colors(game->scene.map.grid[y][x]));
			x++;
		}
		y++;
	}
}

void	draw_map_player(t_game *game, t_map_view *view)
{
	t_vector	corner_px;
	double		size;

	size = view->tile_size / 2;
	corner_px = cell_to_px(view, game->player.position);
	corner_px.x = corner_px.x - (size / 2);
	corner_px.y = corner_px.y - (size / 2);
	draw_square(view->img, corner_px, size, MAP_PLAYER_COLOR);
}

void	draw_map(t_game *game)
{
	fill_image(&game->mlx.frame_buffer, MAP_VOID_COLOR);
	draw_map_grid(game, &game->full_map_view);
	draw_map_fov(game, &game->full_map_view);
	draw_map_player(game, &game->full_map_view);
}

void	draw_minimap(t_game *game)
{
	fill_image(&game->mlx.minimap_buffer, MAP_VOID_COLOR);
	game->minimap_view.center_cell = game->player.position;
	draw_map_grid(game, &game->minimap_view);
	draw_map_fov(game, &game->minimap_view);
	draw_map_player(game, &game->minimap_view);
}
