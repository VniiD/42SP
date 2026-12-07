/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   pair_loop.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: vde-alme <vde-alme@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/02 21:20:22 by vde-alme          #+#    #+#             */
/*   Updated: 2026/12/02 21:20:22 by vde-alme         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"
#include "heap.h"
#include <string.h>
#include <unistd.h>

static void	init_pair_request(t_request *request, t_coder *coder)
{
	t_data	*data;

	data = coder->data;
	memset(request, 0, sizeof(*request));
	request->coder = coder;
	pthread_mutex_lock(&data->state_mutex);
	request->arrival = ++data->pair_counter;
	request->deadline = coder->last_compile_start
		+ data->time_to_burnout;
	pthread_mutex_unlock(&data->state_mutex);
}

static int	pair_ready(t_dongle *left, t_dongle *right,
	t_request *request, long now)
{
	if (left->held || now < left->cooldown_until)
		return (0);
	if (right->held || now < right->cooldown_until)
		return (0);
	if (heap_top(left) != request || heap_top(right) != request)
		return (0);
	return (1);
}

static int	try_acquire_pair(t_coder *coder, t_request *request,
	int first, int second)
{
	t_data	*data;
	long	now;

	data = coder->data;
	pthread_mutex_lock(&data->dongles[first].mutex);
	pthread_mutex_lock(&data->dongles[second].mutex);
	now = get_time_ms();
	if (!request->inserted)
	{
		heap_push(&data->dongles[first], request, data);
		heap_push(&data->dongles[second], request, data);
		request->inserted = 1;
	}
	if (!pair_ready(&data->dongles[first],
			&data->dongles[second], request, now))
	{
		pthread_mutex_unlock(&data->dongles[second].mutex);
		pthread_mutex_unlock(&data->dongles[first].mutex);
		return (0);
	}
	return (finish_acquire(&data->dongles[first],
			&data->dongles[second], request, coder));
}

int	acquire_pair(t_coder *coder, int first, int second)
{
	t_data		*data;
	t_request	request;

	data = coder->data;
	init_pair_request(&request, coder);
	while (!is_stop(data))
	{
		if (try_acquire_pair(coder, &request, first, second))
			return (!is_stop(data));
		usleep(500);
	}
	return (0);
}
