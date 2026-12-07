/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: vde-alme <vde-alme@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/02 21:20:22 by vde-alme          #+#    #+#             */
/*   Updated: 2026/12/02 21:20:22 by vde-alme         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"
#include <stdlib.h>
#include <string.h>

int	init_dongles(t_data *data)
{
	int	i;

	data->dongles = malloc(data->number_of_coders * sizeof(t_dongle));
	if (!data->dongles)
		return (1);
	memset(data->dongles, 0, data->number_of_coders * sizeof(t_dongle));
	i = 0;
	while (i < data->number_of_coders)
	{
		data->dongles[i].heap_capacity = data->number_of_coders;
		data->dongles[i].heap = malloc(data->number_of_coders
				* sizeof(t_request *));
		if (!data->dongles[i].heap)
			return (1);
		memset(data->dongles[i].heap, 0, data->number_of_coders
			* sizeof(t_request *));
		if (pthread_mutex_init(&data->dongles[i].mutex, NULL))
			return (1);
		if (pthread_cond_init(&data->dongles[i].condition, NULL))
			return (1);
		i++;
	}
	return (0);
}

void	destroy_dongles(t_data *data)
{
	int	i;

	i = 0;
	while (i < data->number_of_coders)
	{
		free(data->dongles[i].heap);
		pthread_cond_destroy(&data->dongles[i].condition);
		pthread_mutex_destroy(&data->dongles[i].mutex);
		i++;
	}
	free(data->dongles);
}

int	init_simulation(t_data *data)
{
	int	i;

	i = 0;
	while (i < data->number_of_coders)
	{
		data->coders[i].id = i + 1;
		data->coders[i].data = data;
		data->coders[i].compile_count = 0;
		data->coders[i].last_compile_start = data->start_time;
		i++;
	}
	if (data->number_of_compiles_required == 0)
	{
		set_stop(data);
		return (0);
	}
	return (0);
}

void	destroy_simulation(t_data *data)
{
	destroy_dongles(data);
	free(data->coders);
	pthread_mutex_destroy(&data->state_mutex);
	pthread_mutex_destroy(&data->log_mutex);
}
