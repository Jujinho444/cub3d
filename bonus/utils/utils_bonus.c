/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   time_bonus.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jstrasse <jstrasse@student.42lausanne.ch>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/29 19:17:47 by jstrasse          #+#    #+#             */
/*   Updated: 2026/11/29 19:17:54 by jstrasse         ###   ########.ch       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d_bonus.h"

int	chartab_length(char **tab)
{
	int		i;

	if (!tab)
		return (0);
	i = 0;
	while (tab[i])
		i++;
	return (i);
}

int	count_leading_spaces(char *line)
{
	int	i;

	i = 0;
	while (line[i] == ' ')
		i++;
	return (i);
}

int	is_blank_line(char *line)
{
	int	i;

	i = count_leading_spaces(line);
	return (line[i] == '\n' || line[i] == '\0');
}

int	print_error(char *msg)
{
	write(STDERR_FILENO, "Error\n", 6);
	ft_putendl_fd(msg, STDERR_FILENO);
	return (0);
}

int	system_error(char *msg)
{
	write(STDERR_FILENO, "Error\n", 6);
	perror(msg);
	return (0);
}
