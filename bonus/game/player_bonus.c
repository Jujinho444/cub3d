/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   player_bonus.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jstrasse <jstrasse@student.42lausanne.ch>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/30 11:32:52 by jstrasse          #+#    #+#             */
/*   Updated: 2026/11/30 11:32:52 by jstrasse         ###   ########.ch       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d_bonus.h"

static double	collision_margin(double d)
{
	if (d > 0)
		return (WALL_MARGIN);
	if (d < 0)
		return (-WALL_MARGIN);
	return (0);
}

static void	move_player(t_game *game, t_vector	delta)
{
	t_vector	target;
	char		**grid;
	t_vector	*position;

	position = &game->player.position;
	grid = game->scene.map.grid;
	target = vec_add(*position, delta);
	if (is_walkable(grid[(int)position->y]
			[(int)(target.x + collision_margin(delta.x))]))
		position->x = target.x;
	if (is_walkable(grid[(int)(target.y + collision_margin(delta.y))]
		[(int)position->x]))
		position->y = target.y;
}

static void	rotate_player(t_player *player, double angle)
{
	player->direction = vec_rotate(player->direction, angle);
	player->camera_plane = vec_rotate(player->camera_plane, angle);
}


static t_vector	get_move_direction(t_keys *keys, t_vector player_direction)
{
	int			front;
	int			side;
	t_vector	right;
	t_vector	move_direction;

	front = keys->w - keys->s;
	side = keys->d - keys->a;
	right = vec_perpendicular_right(player_direction);
	move_direction = vec_add(vec_scale(player_direction, front),
			vec_scale(right, side));
	return (vec_normalize(move_direction));
}

void	update_player(t_game *game, double delta_time)
{
	t_player	*player;
	t_vector	move_dir;
	double		move_distance;
	double		angle;

	move_distance = MOVE_SPEED * delta_time;
	angle = ROT_SPEED * delta_time;
	player = &game->player;
	move_dir = get_move_direction(&game->keys, player->direction);
	move_player(game, vec_scale(move_dir, move_distance));
	if (game->keys.left)
		rotate_player(player, -angle);
	if (game->keys.right)
		rotate_player(player, angle);
}

