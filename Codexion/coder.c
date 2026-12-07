/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   coder.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: vde-alme <vde-alme@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/02 21:20:22 by vde-alme          #+#    #+#             */
/*   Updated: 2026/12/02 21:20:22 by vde-alme         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

static int	start_compile(t_coder *coder)
{
	pthread_mutex_lock(&coder->data->state_mutex);
	if (coder->data->stop)
	{
		pthread_mutex_unlock(&coder->data->state_mutex);
		return (0);
	}
	coder->last_compile_start = get_time_ms();
	coder->is_compiling = 1;
	pthread_mutex_unlock(&coder->data->state_mutex);
	print_state(coder->data, coder->id, "is compiling");
	return (1);
}

static void	finish_compile(t_coder *coder)
{
	int	all_done;
	int	i;

	pthread_mutex_lock(&coder->data->state_mutex);
	coder->compile_count++;
	coder->is_compiling = 0;
	all_done = 1;
	i = 0;
	while (i < coder->data->number_of_coders)
	{
		if (coder->data->coders[i].compile_count
			< coder->data->number_of_compiles_required)
			all_done = 0;
		i++;
	}
	if (all_done)
		coder->data->stop = 1;
	pthread_mutex_unlock(&coder->data->state_mutex);
}

static int	get_dongle_indexes(t_coder *coder, int *first, int *second)
{
	t_data	*data;
	int		left;
	int		right;

	data = coder->data;
	left = (coder->id - 1 + data->number_of_coders)
		% data->number_of_coders;
	right = coder->id % data->number_of_coders;
	if (data->number_of_coders == 1)
	{
		*first = 0;
		*second = -1;
		return (0);
	}
	*first = (left < right) * left + (left >= right) * right;
	*second = (left < right) * right + (left >= right) * left;
	return (0);
}

static int	run_compile_cycle(t_coder *coder, int first, int second)
{
	t_data	*data;

	data = coder->data;
	if (!acquire_coder_resources(coder, first, second))
		return (0);
	if (!start_compile(coder))
	{
		release_coder_resources(coder, first, second);
		return (0);
	}
	sleep_until_elapsed(data, data->time_to_compile);
	release_coder_resources(coder, first, second);
	if (is_stop(data))
		return (0);
	finish_compile(coder);
	if (!is_stop(data))
		run_phases(coder);
	return (1);
}

void	*coder_routine(void *arg)
{
	t_coder	*coder;
	int		first;
	int		second;

	coder = (t_coder *)arg;
	get_dongle_indexes(coder, &first, &second);
	while (!is_stop(coder->data))
	{
		if (!run_compile_cycle(coder, first, second))
			break ;
	}
	return (NULL);
}
