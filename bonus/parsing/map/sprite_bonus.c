/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   sprite_bonus.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aganz <aganz@student.42lausanne.ch>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/16 22:17:56 by aganz             #+#    #+#             */
/*   Updated: 2026/12/16 22:23:35 by aganz            ###   ########.fr       */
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
