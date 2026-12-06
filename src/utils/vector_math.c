/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   vector_math.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jstrasse <jstrasse@student.42lausanne.ch>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/06 20:24:01 by jstrasse          #+#    #+#             */
/*   Updated: 2026/12/06 20:24:03 by jstrasse         ###   ########.ch       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

double	vec_length(t_vector vector)
{
	return (hypot(vector.x, vector.y));
}

t_vector	vec_normalize(t_vector vector)
{
	double	length;

	length = vec_length(vector);
	if (length == 0.0)
		return (vec_new(0, 0));
	return (vec_scale(vector, 1 / length));
}
