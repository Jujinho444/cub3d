/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   texture_init_bonus.c                               :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aganz <aganz@student.42lausanne.ch>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/11 15:12:50 by jstrasse          #+#    #+#             */
/*   Updated: 2026/12/22 23:11:42 by aganz            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d_bonus.h"

int	load_texture(void *mlx_ptr, char *path, t_img *img)
{
	img->img_ptr = mlx_xpm_file_to_image(mlx_ptr, path, &img->width,
			&img->height);
	if (!img->img_ptr)
		return (print_error("Failed to load texture"));
	img->data_address = mlx_get_data_addr(img->img_ptr,
			&img->bits_per_pixel, &img->size_line, &img->endian);
	if (img->bits_per_pixel != 32)
		return (print_error("Unsupported bits per pixel"));
	return (1);
}

int	init_textures(t_game *game)
{
	int	i;

	i = 0;
	while (i < TEX_COUNT)
	{
		if (game->scene.texture_path[i] != NULL
			&& !load_texture(game->mlx.mlx_ptr, game->scene.texture_path[i],
				&game->textures[i]))
			return (0);
		if (i == SPRITE && game->scene.texture_path[i] != NULL)
		{
			if (game->textures[SPRITE].width <= 0
				|| game->textures[SPRITE].height <= 0
				|| game->textures[SPRITE].width
				% game->textures[SPRITE].height != 0)
				return (print_error("Invalid sprite texture dimensions"));
		}
		i++;
	}
	return (1);
}
