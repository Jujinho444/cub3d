/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse_file_bonus.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jstrasse <jstrasse@student.42lausanne.ch>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/29 19:16:24 by jstrasse          #+#    #+#             */
/*   Updated: 2026/11/29 19:16:24 by jstrasse         ###   ########.ch       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d_bonus.h"

char	**append_line(char **lines, char *line)
{
	int		length;
	int		i;
	char	**new_lines;

	i = 0;
	length = chartab_length(lines);
	new_lines = malloc(sizeof(char *) * (length + 2));
	if (!new_lines)
	{
		free_char_tab(lines);
		free(line);
		system_error("malloc");
		return (NULL);
	}
	while (i < length)
	{
		new_lines[i] = lines[i];
		i++;
	}
	new_lines[length] = line;
	new_lines[length + 1] = NULL;
	free(lines);
	return (new_lines);
}

char	**read_file(int fd)
{
	char	**lines;
	char	*line;

	lines = ft_calloc(1, sizeof(char *));
	if (!lines)
	{
		system_error("malloc");
		return (NULL);
	}
	line = get_next_line(fd);
	while (line)
	{
		lines = append_line(lines, line);
		if (!lines)
		{
			gnl_cleanup();
			return (NULL);
		}
		line = get_next_line(fd);
	}
	return (lines);
}

char	**load_file(char *path)
{
	int		fd;
	char	**lines;

	if (!check_extension(path))
		return (NULL);
	if (!check_not_directory(path))
		return (NULL);
	fd = open(path, O_RDONLY);
	if (fd == -1)
	{
		system_error(path);
		return (NULL);
	}
	lines = read_file(fd);
	close(fd);
	return (lines);
}

int	parse_content(char **lines, t_scene *scene)
{
	int	map_index;

	map_index = parse_identifiers(lines, scene);
	if (!map_index)
		return (0);
	if (!get_map_size(lines, map_index, &scene->map))
		return (0);
	if (!build_map_grid(lines, map_index, &scene->map))
		return (0);
	if (!validate_map(scene))
		return (0);
	return (1);
}

int	parse_file(char *path, t_scene *scene)
{
	char	**lines;

	lines = load_file(path);
	if (!lines)
		return (0);
	if (!parse_content(lines, scene))
	{
		free_scene(scene);
		free_char_tab(lines);
		return (0);
	}
	free_char_tab(lines);
	return (1);
}
