/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   coder_cycle.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: vde-alme <vde-alme@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/02 21:20:22 by vde-alme          #+#    #+#             */
/*   Updated: 2026/12/02 21:20:22 by vde-alme         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

void	release_pair(t_coder *coder, int first, int second)
{
	t_data	*data;

	data = coder->data;
	release_dongle(&data->dongles[first], data);
	if (second >= 0)
		release_dongle(&data->dongles[second], data);
}

void	run_phases(t_coder *coder)
{
	t_data	*data;

	data = coder->data;
	print_state(data, coder->id, "is debugging");
	sleep_until_elapsed(data, data->time_to_debug);
	if (is_stop(data))
		return ;
	print_state(data, coder->id, "is refactoring");
	sleep_until_elapsed(data, data->time_to_refactor);
}

void	release_coder_resources(t_coder *coder, int first, int second)
{
	t_data	*data;

	data = coder->data;
	if (second < 0)
		release_dongle(&data->dongles[first], data);
	else
		release_pair(coder, first, second);
}
