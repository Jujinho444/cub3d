/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   sprite_bonus.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aganz <aganz@student.42lausanne.ch>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/16 22:17:56 by aganz             #+#    #+#             */
/*   Updated: 2026/12/18 18:59:21 by aganz            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d_bonus.h"

int	check_sprites(t_scene *scene)
{
	int	y;
	int	x;

	y = 0;
	while (scene->map.grid[y])
	{
		x = 0;
		while (scene->map.grid[y][x])
		{
			if (scene->map.grid[y][x] == SPRITE_CHAR)
			{
				if (scene->texture_path[SPRITE] == NULL)
					return (print_error("Sprite has no texture path"));
			}
			x++;
		}
		y++;
	}
	return (1);
}

int	count_sprites(t_map *map)
{
	int	y;
	int	x;
	int	sprite_count;

	y = 0;
	sprite_count = 0;
	while (map->grid[y])
	{
		x = 0;
		while (map->grid[y][x])
		{
			if (map->grid[y][x] == SPRITE_CHAR)
				sprite_count++;
			x++;
		}
		y++;
	}
	return (sprite_count);
}

static void	fill_sprite_tab(t_game *game)
{
	int	y;
	int	x;
	int	i;

	y = 0;
	i = 0;
	while (game->scene.map.grid[y])
	{
		x = 0;
		while (game->scene.map.grid[y][x])
		{
			if (game->scene.map.grid[y][x] == SPRITE_CHAR)
			{
				game->sprites[i].position = vec_new(x + 0.5, y + 0.5);
				i++;
			}
			x++;
		}
		y++;
	}
}

int	init_sprites(t_game *game)
{
	game->sprite_count = count_sprites(&game->scene.map);
	if (game->sprite_count == 0)
		return (1);
	game->sprites = malloc(sizeof(t_sprite) * game->sprite_count);
	if (!game->sprites)
		return (system_error("malloc"));
	fill_sprite_tab(game);
	return (1);
}
