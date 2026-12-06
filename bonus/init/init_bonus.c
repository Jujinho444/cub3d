/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jstrasse <jstrasse@student.42lausanne.ch>    +#+  +:+       +#+      */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/26 10:59:12 by jstrasse          #+#    #+#             */
/*   Updated: 2026/11/26 11:11:23 by jstrasse         ###   ########.ch       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d_bonus.h"

void	init_scene(t_scene *scene)
{
	ft_bzero(scene, sizeof(t_scene));
	scene->ceiling_color = COLOR_UNSET;
	scene->floor_color = COLOR_UNSET;
}

void	init_game(t_game *game)
{
	ft_bzero(game, sizeof(t_game));
	init_scene(&game->scene);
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
