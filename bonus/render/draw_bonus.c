/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   draw_bonus.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jstrasse <jstrasse@student.42lausanne.ch>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/07 14:56:12 by jstrasse          #+#    #+#             */
/*   Updated: 2026/12/07 14:59:24 by jstrasse         ###   ########.ch       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d_bonus.h"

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

void	draw_square(t_img *img, t_vector corner_px, int size, int color)
{
	int	x;
	int	y;

	y = 0;
	corner_px.x = floor(corner_px.x);
	corner_px.y = floor(corner_px.y);
	while (y < size)
	{
		x = 0;
		while (x < size)
		{
			put_pixel(img, corner_px.x + x, corner_px.y + y, color);
			x++;
		}
		y++;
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

void	draw_segment(t_img *img, t_vector start_px, t_vector end_px, int color)
{
	t_vector	delta;
	t_vector	incr;
	int			step;
	int			i;

	delta = vec_subtract(end_px, start_px);
	i = 0;
	if (fabs(delta.x) > fabs(delta.y))
		step = fabs(delta.x);
	else
		step = fabs(delta.y);
	if (step == 0)
	{
		put_pixel(img, start_px.x, start_px.y, color);
		return ;
	}
	incr = vec_divide(delta, step);
	while (i <= step)
	{
		put_pixel(img, start_px.x, start_px.y, color);
		start_px = vec_add(start_px, incr);
		i++;
	}
}
