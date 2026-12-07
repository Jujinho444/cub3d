/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   game_loop_bonus.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jstrasse <jstrasse@student.42lausanne.ch>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/29 19:14:55 by jstrasse          #+#    #+#             */
/*   Updated: 2026/11/29 19:14:55 by jstrasse         ###   ########.ch       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d_bonus.h"

int	game_loop(t_game *game)
{
	double	delta_time;
	double	current_time;

	current_time = get_time_seconds();
	delta_time = current_time - game->last_frame_time;
	game->last_frame_time = current_time;
	if (delta_time > MAX_DELTA_TIME)
		delta_time = MAX_DELTA_TIME;
	if (delta_time < 0)
		delta_time = 0;
	update_player(game, delta_time);
	update_mouse_move(game);
	render_frame(game);
	return (0);
}
