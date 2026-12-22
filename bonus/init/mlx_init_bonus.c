/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   mlx_init_bonus.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aganz <aganz@student.42lausanne.ch>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/09 20:01:57 by jstrasse          #+#    #+#             */
/*   Updated: 2026/12/22 23:10:44 by aganz            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d_bonus.h"

int	init_mlx(t_game *game)
{
	game->mlx.mlx_ptr = mlx_init();
	if (!game->mlx.mlx_ptr)
		return (print_error("Failed to initialize mlx"));
	mlx_do_key_autorepeatoff(game->mlx.mlx_ptr);
	game->mlx.window_ptr = mlx_new_window(game->mlx.mlx_ptr, WIN_WIDTH,
			WIN_HEIGHT, "cub3d");
	if (!game->mlx.window_ptr)
		return (print_error("Failed to open window"));
	if (!init_image(game->mlx.mlx_ptr, &game->mlx.frame_buffer,
			WIN_WIDTH, WIN_HEIGHT))
		return (0);
	if (!init_image(game->mlx.mlx_ptr, &game->mlx.minimap_buffer,
			MINIMAP_SIZE, MINIMAP_SIZE))
		return (0);
	return (init_textures(game));
}

int	init_image(void *mlx_ptr, t_img *img, int width, int height)
{
	img->img_ptr = mlx_new_image(mlx_ptr, width, height);
	if (!img->img_ptr)
		return (print_error("Failed to create new image"));
	img->data_address = mlx_get_data_addr(img->img_ptr,
			&img->bits_per_pixel, &img->size_line, &img->endian);
	if (img->bits_per_pixel != 32)
		return (print_error("Unsupported bits per pixel"));
	img->width = width;
	img->height = height;
	return (1);
}
