/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   sprite_render_bonus.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aganz <aganz@student.42lausanne.ch>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/18 19:19:52 by aganz             #+#    #+#             */
/*   Updated: 2026/12/18 20:10:29 by aganz            ###   ########.fr       */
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
