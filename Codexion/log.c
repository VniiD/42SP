/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   log.c                                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: vde-alme <vde-alme@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/02 21:20:22 by vde-alme          #+#    #+#             */
/*   Updated: 2026/12/02 21:20:22 by vde-alme         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"
#include <stdio.h>
#include <string.h>

void	print_state(t_data *data, int id, const char *message)
{
	pthread_mutex_lock(&data->log_mutex);
	if (!is_stop(data) || strcmp(message, "burned out") == 0)
		printf("%ld %d %s\n",
			get_time_ms() - data->start_time, id, message);
	pthread_mutex_unlock(&data->log_mutex);
}

int	print_usage(void)
{
	fprintf(stderr,
		"Usage: ./codexion number_of_coders time_to_burnout "
		"time_to_compile time_to_debug time_to_refactor "
		"number_of_compiles_required dongle_cooldown fifo|edf|lifo\n");
	return (1);
}
