/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cleanup_bonus.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jstrasse <jstrasse@student.42lausanne.ch>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/08 13:55:55 by jstrasse          #+#    #+#             */
/*   Updated: 2026/12/08 13:56:03 by jstrasse         ###   ########.ch       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d_bonus.h"

static void	destroy_image(void *mlx_ptr, t_img *img)
{
	if (img->img_ptr)
	{
		mlx_destroy_image(mlx_ptr, img->img_ptr);
		img->img_ptr = NULL;
	}
}

static void	destroy_images(t_game *game)
{
	int	i;

	i = 0;
	destroy_image(game->mlx.mlx_ptr, &game->mlx.frame_buffer);
	destroy_image(game->mlx.mlx_ptr, &game->mlx.minimap_buffer);
	while (i < TEX_COUNT)
	{
		destroy_image(game->mlx.mlx_ptr, &game->textures[i]);
		i++;
	}
}

int	cleanup_game(t_game *game)
{
	if (!game)
		return (0);
	if (game->mlx.mlx_ptr != NULL)
	{
		destroy_images(game);
		if (game->mlx.window_ptr)
		{
			mlx_destroy_window(game->mlx.mlx_ptr, game->mlx.window_ptr);
			game->mlx.window_ptr = NULL;
		}
		mlx_do_key_autorepeaton(game->mlx.mlx_ptr);
		mlx_destroy_display(game->mlx.mlx_ptr);
		free(game->mlx.mlx_ptr);
		game->mlx.mlx_ptr = NULL;
	}
	free_scene(&game->scene);
	return (0);
}
