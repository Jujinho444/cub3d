/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   game_loop_bonus.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jstrasse <jstrasse@student.42lausanne.ch>    +#+  +:+       +#+      */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/09 19:59:20 by jstrasse          #+#    #+#             */
/*   Updated: 2026/12/09 19:59:20 by jstrasse         ###   ########.ch       */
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
	if (!game->show_full_map)
		update_player(game, delta_time);
	render_frame(game);
	return (0);
}
