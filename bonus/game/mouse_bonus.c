/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   mouse_bonus.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aganz <aganz@student.42lausanne.ch>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/07 22:27:55 by aganz             #+#    #+#             */
/*   Updated: 2026/12/07 23:09:25 by aganz            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d_bonus.h"


int	handle_mouse_move(int x, int y, t_game *game)
{
	(void)y;
	game->mouse_x = x;
	return (0);
}

void	update_mouse_move(t_game *game)
{
	int		delta_x;
	double	angle;

	delta_x = game->mouse_x - WIN_WIDTH / 2;
	if (delta_x == 0)
		return ;
	angle = delta_x * MOUSE_SENSITIVITY;
	rotate_player(&game->player, angle);
	mlx_mouse_move(game->mlx.mlx_ptr, game->mlx.window_ptr,
		WIN_WIDTH / 2, WIN_HEIGHT / 2);
	game->mouse_x = WIN_WIDTH / 2;
}