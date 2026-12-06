/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   vector_math_bonus.c                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jstrasse <jstrasse@student.42lausanne.ch>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/03 11:43:09 by jstrasse          #+#    #+#             */
/*   Updated: 2026/12/03 11:44:25 by jstrasse         ###   ########.ch       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d_bonus.h"

double	vec_length(t_vector vector)
{
	return (hypot(vector.x, vector.y));
}

t_vector	vec_perpendicular_right(t_vector vector)
{
	t_vector	result;

	result.x = -vector.y;
	result.y = vector.x;
	return (result);
}

t_vector	vec_rotate(t_vector vector, double angle)
{
	t_vector	result;

	result.x = vector.x * cos(angle) - vector.y * sin(angle);
	result.y = vector.x * sin(angle) + vector.y * cos(angle);
	return (result);
}

t_vector	vec_normalize(t_vector vector)
{
	double	length;

	length = vec_length(vector);
	if (length == 0.0)
		return (vec_new(0, 0));
	return (vec_scale(vector, 1 / length));
}
