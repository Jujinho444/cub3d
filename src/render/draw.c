/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   draw.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jstrasse <jstrasse@student.42lausanne.ch>    +#+  +:+       +#+      */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/27 23:34:02 by jstrasse          #+#    #+#             */
/*   Updated: 2026/11/28 10:02:37 by jstrasse         ###   ########.ch       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

void	put_pixel(t_img *img, int x, int y, int color)
{
	char	*pixel_address;

	if (x < 0 || x >= img->width)
		return ;
	if (y < 0 || y >= img->height)
		return ;
	pixel_address = img->data_address + y * img->size_line
		+ x * (img->bits_per_pixel / 8);
	*(unsigned int *)pixel_address = color;
}

void	draw_square(t_img *img, t_point pixel, int size, int color)
{
	int	x;
	int	y;

	y = 0;
	while (y < size)
	{
		x = 0;
		while (x < size)
		{
			put_pixel(img, pixel.x + x, pixel.y + y, color);
			x++;
		}
		y++;
	}
}

void	draw_minimap_ray(t_game *game, t_vector direction, t_vector position)
{
	double	px;
	double	py;
	int		i;
	t_img	*img;

	img = &game->mlx.frame_buffer;
	i = 0;
	while (i < MINIMAP_TILE)
	{
		px = position.x * MINIMAP_TILE + direction.x * i;
		py = position.y * MINIMAP_TILE + direction.y * i;
		put_pixel(img, (int)px, (int)py, MINIMAP_FOV_COLOR);
		i++;
	}
}

void	draw_column(t_game *game, t_column *col, int x)
{
	int	y;
	int	color;

	y = 0;
	while (y < col->draw_start)
	{
		put_pixel(&game->mlx.frame_buffer, x, y, game->scene.ceiling_color);
		y++;
	}
	while (y <= col->draw_end)
	{
		color = get_texel(col->texture, col->tex_x, (int)col->tex_y);
		col->tex_y += col->tex_step;
		put_pixel(&game->mlx.frame_buffer, x, y, color);
		y++;
	}
	while (y < game->mlx.frame_buffer.height)
	{
		put_pixel(&game->mlx.frame_buffer, x, y, game->scene.floor_color);
		y++;
	}
}
