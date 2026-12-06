/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   vector_bonus.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jstrasse <jstrasse@student.42lausanne.ch>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/03 11:45:56 by jstrasse          #+#    #+#             */
/*   Updated: 2026/12/03 11:48:25 by jstrasse         ###   ########.ch       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d_bonus.h"

t_vector	vec_new(double x, double y)
{
	t_vector	result;

	result.x = x;
	result.y = y;
	return (result);
}

t_vector	vec_add(t_vector vector_a, t_vector vector_b)
{
	t_vector	result;

	result.x = vector_a.x + vector_b.x;
	result.y = vector_a.y + vector_b.y;
	return (result);
}

t_vector	vec_subtract(t_vector vector_a, t_vector vector_b)
{
	t_vector	result;

	result.x = vector_a.x - vector_b.x;
	result.y = vector_a.y - vector_b.y;
	return (result);
}

t_vector	vec_scale(t_vector vector, double factor)
{
	t_vector	result;

	result.x = vector.x * factor;
	result.y = vector.y * factor;
	return (result);
}

t_vector	vec_divide(t_vector vector, double divisor)
{
	t_vector	result;

	if (divisor == 0)
		return (vec_new(0, 0));
	result.x = vector.x / divisor;
	result.y = vector.y / divisor;
	return (result);
}
