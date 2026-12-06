/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   path_validation_bonus.c                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jstrasse <jstrasse@student.42lausanne.ch>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/29 19:16:29 by jstrasse          #+#    #+#             */
/*   Updated: 2026/11/29 19:16:29 by jstrasse         ###   ########.ch       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d_bonus.h"

int	check_extension(char *filename)
{
	int	length;

	length = ft_strlen(filename);
	if (length < 5 || ft_strncmp(filename + length - 4, ".cub", 4))
		return (print_error("Wrong filename extension"));
	if (filename[length - 5] == '/')
		return (print_error("Wrong filename extension"));
	return (1);
}

int	check_not_directory(char *filename)
{
	int	fd;

	fd = open(filename, O_DIRECTORY | O_RDONLY);
	if (fd != -1)
	{
		close(fd);
		errno = EISDIR;
		return (system_error(filename));
	}
	return (1);
}
