/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init_bonus.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jstrasse <jstrasse@student.42lausanne.ch>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/08 13:57:17 by jstrasse          #+#    #+#             */
/*   Updated: 2026/12/08 13:59:45 by jstrasse         ###   ########.ch       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d_bonus.h"

void	init_scene(t_scene *scene)
{
	ft_bzero(scene, sizeof(t_scene));
	scene->ceiling_color = COLOR_UNSET;
	scene->floor_color = COLOR_UNSET;
}

void	init_minimap_view(t_map_view *view, t_img *img)
{
	view->img = img;
	view->center_cell = vec_new(0, 0);
	view->center_px.x = MINIMAP_SIZE / 2;
	view->center_px.y = MINIMAP_SIZE / 2;
	view->tile_size = MINIMAP_TILE;
	view->size_px.x = MINIMAP_SIZE;
	view->size_px.y = MINIMAP_SIZE;
}

void	init_game(t_game *game)
{
	ft_bzero(game, sizeof(t_game));
	init_minimap_view(&game->minimap_view, &game->mlx.minimap_buffer);
	init_scene(&game->scene);
}

void	init_full_map_view(t_map_view *view, t_map *map, t_img *img)
{
	int	grid_width;
	int	grid_height;

	grid_width = map->width + 2;
	grid_height = map->height + 2;
	if ((WIN_WIDTH / grid_width) < (WIN_HEIGHT / grid_height))
		view->tile_size = WIN_WIDTH / grid_width;
	else
		view->tile_size = WIN_HEIGHT / grid_height;
	if (view->tile_size < 1)
		view->tile_size = 1;
	view->img = img;
	view->center_cell = vec_new(grid_width / 2.0, grid_height / 2.0);
	view->center_px = vec_new(WIN_WIDTH / 2, WIN_HEIGHT / 2);
	view->size_px.x = WIN_WIDTH;
	view->size_px.y = WIN_HEIGHT;
}

void	init_player(t_game *game)
{
	t_player	*player;
	t_vector	perpendicular_right;

	player = &game->player;
	player->position = game->scene.start_position;
	if (game->scene.start_orientation == 'N')
		player->direction = vec_new(0, -1);
	else if (game->scene.start_orientation == 'S')
		player->direction = vec_new(0, 1);
	else if (game->scene.start_orientation == 'E')
		player->direction = vec_new(1, 0);
	else if (game->scene.start_orientation == 'W')
		player->direction = vec_new(-1, 0);
	perpendicular_right = vec_perpendicular_right(player->direction);
	player->camera_plane = vec_scale(perpendicular_right, CAMERA_PLANE_LENGTH);
}
