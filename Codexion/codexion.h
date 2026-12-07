/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   codexion.h                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: vde-alme <vde-alme@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/02 21:20:22 by vde-alme          #+#    #+#             */
/*   Updated: 2026/12/02 21:20:22 by vde-alme         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef CODEXION_H
# define CODEXION_H

# include <pthread.h>
# include <sys/time.h>

# define FIFO 0
# define EDF 1
# define LIFO 2

typedef struct s_request
{
	struct s_coder	*coder;
	long			arrival;
	long			deadline;
	int				granted;
	int				inserted;
}	t_request;

typedef t_request	*t_request_ptr;

typedef struct s_dongle
{
	pthread_mutex_t	mutex;
	pthread_cond_t	condition;
	t_request		**heap;
	int				heap_size;
	int				heap_capacity;
	int				held;
	long			cooldown_until;
	long			arrival_counter;
}	t_dongle;

typedef struct s_coder
{
	int				id;
	int				compile_count;
	int				is_compiling;
	long			last_compile_start;
	struct s_data	*data;
	pthread_t		thread;
}	t_coder;

typedef struct s_data
{
	int				number_of_coders;
	long			time_to_burnout;
	long			time_to_compile;
	long			time_to_debug;
	long			time_to_refactor;
	int				number_of_compiles_required;
	long			dongle_cooldown;
	int				scheduler;
	long			start_time;
	int				stop;
	int				burned_out;
	long			pair_counter;
	pthread_mutex_t	state_mutex;
	pthread_mutex_t	log_mutex;
	t_dongle		*dongles;
	t_coder			*coders;
	pthread_t		monitor;
}	t_data;

long	get_time_ms(void);
int		parse_positive(const char *text, long *value);
int		parse_required(const char *text, int *value);
int		is_stop(t_data *data);
void	set_stop(t_data *data);
void	print_state(t_data *data, int id, const char *message);
int		request_priority(t_data *data, t_request *a, t_request *b);
void	heap_swap(t_request **heap, int a, int b);
int		heap_push(t_dongle *dongle, t_request *request, t_data *data);
void	try_grant_dongle(t_dongle *dongle, t_data *data);
int		acquire_dongle(t_dongle *dongle, t_coder *coder);
void	release_dongle(t_dongle *dongle, t_data *data);
void	sleep_until_elapsed(t_data *data, long duration);
void	*coder_routine(void *arg);
int		acquire_pair(t_coder *coder, int first, int second);
int		acquire_coder_resources(t_coder *coder, int first, int second);
int		finish_acquire(t_dongle *left, t_dongle *right,
			t_request *request, t_coder *coder);
void	release_pair(t_coder *coder, int first, int second);
void	release_coder_resources(t_coder *coder, int first, int second);
void	run_phases(t_coder *coder);
void	*monitor_routine(void *arg);
void	print_burnout(t_data *data, int coder_id);
int		init_dongles(t_data *data);
void	destroy_dongles(t_data *data);
int		init_simulation(t_data *data);
void	destroy_simulation(t_data *data);
int		run_simulation(t_data *data);
int		print_usage(void);

#endif
