/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   monitor.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: vde-alme <vde-alme@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/02 21:20:22 by vde-alme          #+#    #+#             */
/*   Updated: 2026/12/02 21:20:22 by vde-alme         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"
#include <stdio.h>
#include <unistd.h>

static int	find_burnout(t_data *data)
{
	int	i;

	i = 0;
	while (i < data->number_of_coders)
	{
		if (!data->coders[i].is_compiling
			&& get_time_ms() - data->coders[i].last_compile_start
			>= data->time_to_burnout)
			return (i + 1);
		i++;
	}
	return (0);
}

void	print_burnout(t_data *data, int coder_id)
{
	pthread_mutex_lock(&data->log_mutex);
	printf("%ld %d burned out\n",
		get_time_ms() - data->start_time, coder_id);
	pthread_mutex_unlock(&data->log_mutex);
}

static void	wake_dongles(t_data *data)
{
	int	i;

	i = 0;
	while (i < data->number_of_coders)
	{
		pthread_mutex_lock(&data->dongles[i].mutex);
		pthread_cond_broadcast(&data->dongles[i].condition);
		pthread_mutex_unlock(&data->dongles[i].mutex);
		i++;
	}
}

void	*monitor_routine(void *arg)
{
	t_data	*data;
	int		burned_out;

	data = (t_data *)arg;
	while (!is_stop(data))
	{
		pthread_mutex_lock(&data->state_mutex);
		data->burned_out = find_burnout(data);
		if (data->burned_out)
			data->stop = 1;
		burned_out = data->burned_out;
		pthread_mutex_unlock(&data->state_mutex);
		if (burned_out)
		{
			print_burnout(data, burned_out);
			wake_dongles(data);
			break ;
		}
		wake_dongles(data);
		usleep(500);
	}
	return (NULL);
}
