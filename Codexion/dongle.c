/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   dongle.c                                           :+:      :+:    :+:   */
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

void	try_grant_dongle(t_dongle *dongle, t_data *data)
{
	t_request	*request;

	if (is_stop(data) || dongle->held
		|| get_time_ms() < dongle->cooldown_until)
		return ;
	request = heap_top(dongle);
	if (!request)
		return ;
	heap_pop(dongle, data);
	dongle->held = 1;
	request->granted = 1;
	pthread_cond_broadcast(&dongle->condition);
}

static int	wait_for_dongle(t_dongle *dongle, t_request *request,
	t_coder *coder)
{
	while (!request->granted)
	{
		if (is_stop(coder->data))
			return (0);
		pthread_cond_wait(&dongle->condition, &dongle->mutex);
		try_grant_dongle(dongle, coder->data);
	}
	return (1);
}

static void	init_dongle_request(t_dongle *dongle, t_request *request,
	t_coder *coder)
{
	memset(request, 0, sizeof(*request));
	request->coder = coder;
	dongle->arrival_counter++;
	request->arrival = dongle->arrival_counter;
	pthread_mutex_lock(&coder->data->state_mutex);
	request->deadline = coder->last_compile_start
		+ coder->data->time_to_burnout;
	pthread_mutex_unlock(&coder->data->state_mutex);
}

int	acquire_dongle(t_dongle *dongle, t_coder *coder)
{
	t_request	request;

	pthread_mutex_lock(&dongle->mutex);
	init_dongle_request(dongle, &request, coder);
	if (heap_push(dongle, &request, coder->data))
	{
		set_stop(coder->data);
		pthread_mutex_unlock(&dongle->mutex);
		return (0);
	}
	try_grant_dongle(dongle, coder->data);
	if (!wait_for_dongle(dongle, &request, coder))
	{
		pthread_mutex_unlock(&dongle->mutex);
		return (0);
	}
	pthread_mutex_unlock(&dongle->mutex);
	print_state(coder->data, coder->id, "has taken a dongle");
	return (!is_stop(coder->data));
}

void	release_dongle(t_dongle *dongle, t_data *data)
{
	pthread_mutex_lock(&dongle->mutex);
	dongle->held = 0;
	dongle->cooldown_until = get_time_ms() + data->dongle_cooldown;
	pthread_cond_broadcast(&dongle->condition);
	pthread_mutex_unlock(&dongle->mutex);
}
