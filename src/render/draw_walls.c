/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   draw_walls.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aganz <aganz@student.42lausanne.ch>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/05 17:29:58 by aganz             #+#    #+#             */
/*   Updated: 2026/12/05 23:07:10 by aganz            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

int	get_texture_color(t_img *texture, int x, int y)
{
	char	*address;

	address = texture->data_address + y * texture->line_length
		+ x * (texture->bits_per_pixel / 8);
	return (*(unsigned int *)address);
}

void	compute_texture_x(t_game *game, t_ray *ray)
{
	int	width;

	width = game->textures[ray->wall].width;
	if (ray->last_axis == 0)
		ray->point_of_impact = game->player.position.y + ray->distance_to_wall
			* ray->ray_dir.y;
	else
		ray->point_of_impact = game->player.position.x + ray->distance_to_wall
			* ray->ray_dir.x;
	ray->point_of_impact -= floor(ray->point_of_impact);
	ray->tex_x = (int)(ray->point_of_impact * width);
	if ((ray->last_axis == 0 && ray->ray_dir.x < 0)
		|| (ray->last_axis == 1 && ray->ray_dir.y > 0))
		ray->tex_x = width - ray->tex_x - 1;
}

void	draw_column(t_game *game, t_ray *ray, int x)
{
	t_img	*texture;
	int		y;
	int		tex_y;
	double	tex_pos;
	double	tex_step;

	texture = &game->textures[ray->wall];
	tex_step = (double)texture->height / ray->line_height;
	tex_pos = (ray->draw_start - (WIN_HEIGHT / 2 - ray->line_height / 2))
		* tex_step;
	y = ray->draw_start;
	while (y <= ray->draw_end)
	{
		tex_y = (int)tex_pos;
		if (tex_y >= texture->height)
			tex_y = texture->height - 1;
		put_pixel(&game->mlx.frame_buffer, x, y,
				get_texture_color(texture, ray->tex_x, tex_y));
		tex_pos += tex_step;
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
		compute_texture_x(game, &ray);
		compute_wall(&ray);
		draw_column(game, &ray, x);
		x++;
	}
}
