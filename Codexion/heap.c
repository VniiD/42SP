/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   heap.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: vde-alme <vde-alme@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/02 21:20:22 by vde-alme          #+#    #+#             */
/*   Updated: 2026/12/02 21:20:22 by vde-alme         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "heap.h"
#include <stdlib.h>

int	request_priority(t_data *data, t_request *a, t_request *b)
{
	if (data->scheduler == FIFO)
	{
		if (a->arrival != b->arrival)
			return (a->arrival < b->arrival);
		return (a->coder->id < b->coder->id);
	}
	if (data->scheduler == LIFO)
	{
		if (a->arrival != b->arrival)
			return (a->arrival > b->arrival);
		return (a->coder->id > b->coder->id);
	}
	if (a->deadline != b->deadline)
		return (a->deadline < b->deadline);
	if (a->coder->id != b->coder->id)
		return (a->coder->id < b->coder->id);
	return (a->arrival < b->arrival);
}

void	heap_swap(t_request **heap, int a, int b)
{
	t_request	*tmp;

	tmp = heap[a];
	heap[a] = heap[b];
	heap[b] = tmp;
}

int	heap_push(t_dongle *dongle, t_request *request, t_data *data)
{
	int	i;
	int	parent;

	if (dongle->heap_size == dongle->heap_capacity)
		return (1);
	i = dongle->heap_size++;
	dongle->heap[i] = request;
	while (i > 0)
	{
		parent = (i - 1) / 2;
		if (!request_priority(data, dongle->heap[i],
				dongle->heap[parent]))
			break ;
		heap_swap(dongle->heap, i, parent);
		i = parent;
	}
	return (0);
}

t_request	*heap_top(t_dongle *dongle)
{
	if (dongle->heap_size == 0)
		return (NULL);
	return (dongle->heap[0]);
}
