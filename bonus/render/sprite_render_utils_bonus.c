/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   sprite_render_utils_bonus.c                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aganz <aganz@student.42lausanne.ch>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/18 19:20:39 by aganz             #+#    #+#             */
/*   Updated: 2026/12/19 01:53:43 by aganz            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d_bonus.h"

static void	transform_sprite(t_player *player, t_vector rel, double *depth,
	double *right)
{
	double	inv_det;

	inv_det = 1 / (player->camera_plane.x * player->direction.y
			- player->direction.x * player->camera_plane.y);
	*right = inv_det * (player->direction.y * rel.x
			- player->direction.x * rel.y);
	*depth = inv_det * (player->camera_plane.x * rel.y
			- player->camera_plane.y * rel.x);
}

static void	limit_sprite_view(t_sprite_view *view)
{
	view->start.x = view->real_left;
	if (view->start.x < 0)
		view->start.x = 0;
	view->end.x = view->real_left + view->size - 1;
	if (view->end.x > WIN_WIDTH - 1)
		view->end.x = WIN_WIDTH - 1;
	view->start.y = view->real_top;
	if (view->start.y < 0)
		view->start.y = 0;
	view->end.y = view->real_top + view->size - 1;
	if (view->end.y > WIN_HEIGHT - 1)
		view->end.y = WIN_HEIGHT - 1;
}

int	project_sprite(t_player *player, t_sprite *sprite, t_sprite_view *view)
{
	t_vector	rel;
	double		right;
	double		camera_x;
	int			column;

	rel = vec_subtract(sprite->position, player->position);
	transform_sprite(player, rel, &view->depth, &right);
	if (view->depth <= SPRITE_MIN_DEPTH)
		return (0);
	camera_x = right / view->depth;
	column = (1 + camera_x) * WIN_WIDTH / 2;
	view->size = WIN_HEIGHT / view->depth;
	view->real_left = column - view->size / 2;
	view->real_top = WIN_HEIGHT / 2 - view->size / 2;
	limit_sprite_view(view);
	return (1);
}
