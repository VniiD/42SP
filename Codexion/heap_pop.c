/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   heap_pop.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: vde-alme <vde-alme@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/02 21:20:22 by vde-alme          #+#    #+#             */
/*   Updated: 2026/12/02 21:20:22 by vde-alme         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "heap.h"

static int	get_next(t_dongle *dongle, t_data *data, int i)
{
	int	left;
	int	right;
	int	next;

	left = (2 * i) + 1;
	right = (2 * i) + 2;
	next = i;
	if (left < dongle->heap_size
		&& request_priority(data, dongle->heap[left], dongle->heap[next]))
		next = left;
	if (right < dongle->heap_size
		&& request_priority(data, dongle->heap[right], dongle->heap[next]))
		next = right;
	return (next);
}

t_request	*heap_pop(t_dongle *dongle, t_data *data)
{
	t_request	*result;
	int			i;
	int			next;

	if (dongle->heap_size == 0)
		return (NULL);
	result = dongle->heap[0];
	dongle->heap_size--;
	if (dongle->heap_size == 0)
		return (result);
	dongle->heap[0] = dongle->heap[dongle->heap_size];
	i = 0;
	while (1)
	{
		next = get_next(dongle, data, i);
		if (next == i)
			break ;
		heap_swap(dongle->heap, i, next);
		i = next;
	}
	return (result);
}
