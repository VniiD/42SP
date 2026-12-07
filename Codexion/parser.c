/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parser.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: vde-alme <vde-alme@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/02 21:20:22 by vde-alme          #+#    #+#             */
/*   Updated: 2026/12/02 21:20:22 by vde-alme         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"
#include <limits.h>

int	parse_positive(const char *text, long *value)
{
	long	result;
	int		i;
	int		digit;

	if (!text || !text[0])
		return (1);
	result = 0;
	i = 0;
	while (text[i])
	{
		if (text[i] < '0' || text[i] > '9')
			return (1);
		digit = text[i] - '0';
		if (result > (INT_MAX - digit) / 10)
			return (1);
		result = (result * 10) + digit;
		i++;
	}
	*value = result;
	return (0);
}

int	parse_required(const char *text, int *value)
{
	long	result;

	if (parse_positive(text, &result))
		return (1);
	if (result < 1)
		return (1);
	*value = (int)result;
	return (0);
}
