/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   sprite_render_bonus.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aganz <aganz@student.42lausanne.ch>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/18 19:19:52 by aganz             #+#    #+#             */
/*   Updated: 2026/12/19 01:29:27 by aganz            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d_bonus.h"

static void	compute_sprite_distance(t_game *game)
{
	t_vector	rel;
	int			i;

	i = 0;
	while (i < game->sprite_count)
	{
		rel = vec_subtract(game->sprites[i].position, game->player.position);
		game->sprites[i].distance = rel.x * rel.x + rel.y * rel.y;
		i++;
	}
}

void	sort_sprites(t_game *game)
{
	int			i;
	int			swapped;
	t_sprite	tmp;

	compute_sprite_distance(game);
	swapped = 1;
	while (swapped == 1)
	{
		swapped = 0;
		i = 0;
		while (i < game->sprite_count - 1)
		{
			if (game->sprites[i].distance < game->sprites[i + 1].distance)
			{
				tmp = game->sprites[i];
				game->sprites[i] = game->sprites[i + 1];
				game->sprites[i + 1] = tmp;
				swapped = 1;
			}
			i++;
		}
	}
}

static void	draw_sprite_column(t_game *game, t_sprite_view *view,
	int x, int tex_x)
{
	int		y;
	int		tex_y;
	int		color;
	t_img	*texture;

	texture = &game->textures[SPRITE];
	y = view->start.y;
	while (y <= view->end.y)
	{
		tex_y = (y - view->real_top) * texture->height / view->size;
		color = get_texel(texture, tex_x, tex_y);
		if ((color & 0xFFFFFF) != TRANSPARENT_COLOR)
			put_pixel(&game->mlx.frame_buffer, x, y, color);
		y++;
	}
}

static void	draw_sprite(t_game *game, t_sprite_view *view, int frame)
{
	int		x;
	int		tex_x;
	t_img	*texture;

	texture = &game->textures[SPRITE];
	x = view->start.x;
	while (x <= view->end.x)
	{
		if (view->depth < game->z_buffer[x])
		{
			tex_x = frame * texture->height + (x - view->real_left)
				* texture->height / view->size;
			draw_sprite_column(game, view, x, tex_x);
		}
		x++;
	}
}

void	render_sprites(t_game *game)
{
	int				i;
	int				frame;
	int				frame_count;
	t_sprite_view	view;

	if (game->sprite_count == 0)
		return ;
	sort_sprites(game);
	frame_count = game->textures[SPRITE].width / game->textures[SPRITE].height;
	frame = (long)(get_time_seconds() * SPRITE_FPS) % frame_count;
	i = 0;
	while (i < game->sprite_count)
	{
		if (project_sprite(&game->player, &game->sprites[i], &view))
			draw_sprite(game, &view, frame);
		i++;
	}
}
