/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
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

static int	parse_args(t_data *data, int argc, char **argv)
{
	long	number;

	if (argc != 9)
		return (1);
	if (parse_positive(argv[1], &number)
		|| number < 1
		|| parse_positive(argv[2], &data->time_to_burnout)
		|| parse_positive(argv[3], &data->time_to_compile)
		|| parse_positive(argv[4], &data->time_to_debug)
		|| parse_positive(argv[5], &data->time_to_refactor)
		|| parse_required(argv[6], &data->number_of_compiles_required)
		|| parse_positive(argv[7], &data->dongle_cooldown)
		|| (strcmp(argv[8], "fifo") && strcmp(argv[8], "edf")
			&& strcmp(argv[8], "lifo")))
		return (1);
	data->number_of_coders = (int)number;
	data->scheduler = FIFO;
	if (!strcmp(argv[8], "edf"))
		data->scheduler = EDF;
	if (!strcmp(argv[8], "lifo"))
		data->scheduler = LIFO;
	return (0);
}

static int	init_data(t_data *data)
{
	if (pthread_mutex_init(&data->state_mutex, NULL)
		|| pthread_mutex_init(&data->log_mutex, NULL))
		return (1);
	data->coders = malloc(data->number_of_coders * sizeof(t_coder));
	if (!data->coders)
		return (1);
	memset(data->coders, 0, data->number_of_coders * sizeof(t_coder));
	if (init_dongles(data))
		return (1);
	data->start_time = get_time_ms();
	init_simulation(data);
	return (0);
}

int	main(int argc, char **argv)
{
	t_data	data;

	memset(&data, 0, sizeof(data));
	if (parse_args(&data, argc, argv))
		return (print_usage());
	if (init_data(&data))
		return (1);
	run_simulation(&data);
	destroy_simulation(&data);
	return (0);
}
