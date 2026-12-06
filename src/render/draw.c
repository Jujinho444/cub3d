/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   draw.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jstrasse <jstrasse@student.42lausanne.ch>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/29 19:11:01 by jstrasse          #+#    #+#             */
/*   Updated: 2026/11/29 19:11:15 by jstrasse         ###   ########.ch       */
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
