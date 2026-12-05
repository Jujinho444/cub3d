/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   draw_walls.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aganz <aganz@student.42lausanne.ch>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/05 17:29:58 by aganz             #+#    #+#             */
/*   Updated: 2026/12/05 18:03:04 by aganz            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

int	get_wall_color(t_textures wall)
{
	if (wall == NORTH)
		return (0xFF0000);
	else if (wall == SOUTH)
		return (0x0000FF);
	else if (wall == WEST)
		return (0x00FF00);
	else
		return (0xFFFF00);
}

void	draw_column(t_game *game, t_ray *ray, int x)
{
	int	color;
	int	y;

	color = get_wall_color(ray->wall);
	y = ray->draw_start;
	while (y <= ray->draw_end)
	{
		put_pixel(&game->mlx.frame_buffer, x, y, color);
		y++;
	}
}

void	render_walls(t_game *game)
{
	int		x;
	t_ray	ray;

	x = 0;
	while (x <= WIN_WIDTH - 1)
	{
		init_ray(game, &ray, x);
		init_step(game, &ray);
		perform_dda(game, &ray);
		set_wall_hit(&ray);
		compute_wall(&ray);
		draw_column(game, &ray, x);
		x++;
	}
}
