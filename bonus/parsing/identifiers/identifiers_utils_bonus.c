/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   identifiers_utils_bonus.c                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aganz <aganz@student.42lausanne.ch>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/11 15:13:06 by jstrasse          #+#    #+#             */
/*   Updated: 2026/12/16 22:11:15 by aganz            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d_bonus.h"

int	get_identifier(char *line)
{
	static const char	*identifiers[ID_COUNT] = {"NO", "SO",
		"WE", "EA", "DO", "SP", "F", "C"};
	int					index;

	index = 0;
	line = line + count_leading_spaces(line);
	while (index < ID_COUNT)
	{
		if (!ft_strncmp(line, identifiers[index], ft_strlen(identifiers[index]))
			&& line[ft_strlen(identifiers[index])] == ' ')
			return (index);
		index++;
	}
	return (-1);
}

int	is_id_set(t_scene *scene, int identifier)
{
	if (identifier < TEX_COUNT)
		return (scene->texture_path[identifier] != NULL);
	else if (identifier == FLOOR)
		return (scene->floor_color != COLOR_UNSET);
	return (scene->ceiling_color != COLOR_UNSET);
}

int	all_id_found(t_scene *scene)
{
	int	id;

	id = 0;
	while (id < ID_COUNT)
	{
		if (!is_id_set(scene, id) && id != DOOR && id != SPRITE)
			return (0);
		id++;
	}
	return (1);
}
