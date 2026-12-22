/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main_bonus.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aganz <aganz@student.42lausanne.ch>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/09 19:56:35 by jstrasse          #+#    #+#             */
/*   Updated: 2026/12/22 16:07:08 by aganz            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d_bonus.h"

static void	setup_hooks(t_game *game)
{
	mlx_hook(game->mlx.window_ptr, DestroyNotify, StructureNotifyMask,
		close_game, game);
	mlx_hook(game->mlx.window_ptr, KeyPress, KeyPressMask,
		handle_keypress, game);
	mlx_hook(game->mlx.window_ptr, KeyRelease, KeyReleaseMask,
		handle_keyrelease, game);
	mlx_hook(game->mlx.window_ptr, MotionNotify, PointerMotionMask,
		handle_mouse_move, game);
	mlx_hook(game->mlx.window_ptr, ButtonPress, ButtonPressMask,
		handle_mouse_press, game);
	mlx_hook(game->mlx.window_ptr, ButtonRelease, ButtonReleaseMask,
		handle_mouse_release, game);
	game->mouse_x = WIN_WIDTH / 2;
	game->mouse_enabled = 0;
}

static void	launch_game(t_game *game)
{
	setup_hooks(game);
	mlx_loop_hook(game->mlx.mlx_ptr, game_loop, game);
	game->last_frame_time = get_time_seconds();
	mlx_loop(game->mlx.mlx_ptr);
}

int	main(int argc, char **argv)
{
	t_game	game;

	if (argc != 2)
	{
		print_error("Wrong number of arguments in program");
		return (1);
	}
	init_game(&game);
	if (!parse_file(argv[1], &game.scene) || !init_sprites(&game))
	{
		cleanup_game(&game);
		return (1);
	}
	init_player(&game);
	init_full_map_view(&game.full_map_view,
		&game.scene.map, &game.mlx.frame_buffer);
	if (!init_mlx(&game))
	{
		cleanup_game(&game);
		return (1);
	}
	launch_game(&game);
	return (0);
}
