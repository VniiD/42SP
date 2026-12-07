/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   pair_helper.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: vde-alme <vde-alme@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/03 17:35:51 by vde-alme          #+#    #+#             */
/*   Updated: 2026/12/03 17:35:51 by vde-alme         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"
#include "heap.h"

int	finish_acquire(t_dongle *left, t_dongle *right,
	t_request *request, t_coder *coder)
{
	t_data	*data;

	data = coder->data;
	heap_pop(left, data);
	heap_pop(right, data);
	left->held = 1;
	right->held = 1;
	request->granted = 1;
	pthread_mutex_unlock(&right->mutex);
	pthread_mutex_unlock(&left->mutex);
	print_state(data, coder->id, "has taken a dongle");
	print_state(data, coder->id, "has taken a dongle");
	return (1);
}

int	acquire_coder_resources(t_coder *coder, int first, int second)
{
	t_data	*data;

	data = coder->data;
	if (second < 0)
		return (0);
	return (acquire_pair(coder, first, second));
}
