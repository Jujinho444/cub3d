/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   colors_bonus.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jstrasse <jstrasse@student.42lausanne.ch>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/29 19:15:45 by jstrasse          #+#    #+#             */
/*   Updated: 2026/11/29 19:15:45 by jstrasse         ###   ########.ch       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d_bonus.h"

int	read_component(char *string, int *i, int *component)
{
	int	start;

	(*component) = 0;
	(*i) += count_leading_spaces(&string[*i]);
	start = (*i);
	while (ft_isdigit(string[*i]))
	{
		(*component) = (*component) * 10 + (string[*i] - '0');
		if ((*component) > 255)
			return (print_error("Color value out of range"));
		(*i)++;
	}
	if (start == (*i))
		return (print_error("Missing color value"));
	(*i) += count_leading_spaces(&string[*i]);
	return (1);
}

int	parse_color(char *value)
{
	int	i;
	int	rgb[3];
	int	j;

	j = 0;
	i = 0;
	while (j < 3)
	{
		if (!read_component(value, &i, &rgb[j]))
			return (COLOR_UNSET);
		if ((value[i] != ',' && j != 2) || (value[i] != '\0' && j == 2))
		{
			print_error("Incorrect color format");
			return (COLOR_UNSET);
		}
		i++;
		j++;
	}
	return (rgb[0] << 16 | rgb[1] << 8 | rgb[2]);
}
