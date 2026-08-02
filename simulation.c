/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   simulation.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: achahi <achahi@student.1337.ma>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/07/31 16:10:22 by achahi            #+#    #+#             */
/*   Updated: 2026/08/02 18:42:28 by achahi           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

int simulation_finished(t_simulation *simulation)
{
	int ended;

	pthread_mutex_lock(&simulation->stop_mutex);
	ended = simulation->sim_ended;
	pthread_mutex_unlock(&simulation->stop_mutex);
	return (ended);
}

void stop_simulation(t_simulation *simulation)
{
	pthread_mutex_lock(&simulation->stop_mutex);
	simulation->sim_ended = 1;
	pthread_mutex_unlock(&simulation->stop_mutex);
}

int check_for_burnout(t_simulation *simulation)
{
	int		i;
	long	now;
	long	since;

	now = get_time_ms();
	i = 0;
	while (i < simulation->table.number_of_coders)
	{
		pthread_mutex_lock(&simulation->coders[i].state_mutex);
		since = now - simulation->coders[i].last_compile_start;
		pthread_mutex_unlock(&simulation->coders[i].state_mutex);
		if (since > simulation->table.time_to_burnout)
		{
			pthread_mutex_lock(&simulation->print_mutex);
			printf("[%6ld ms] coder %d burned out and quit\n",
				now - simulation->start_time, simulation->coders[i].id);
			pthread_mutex_unlock(&simulation->print_mutex);
			return (1);
		}
		i++;
	}
	return (0);
}

int check_if_everyone_finished(t_simulation *simulation)
{
	int	i;
	int	done;

	i = 0;
	done = 1;
	while (i < simulation->table.number_of_coders)
	{
		pthread_mutex_lock(&simulation->coders[i].state_mutex);
		if (simulation->coders[i].compile_count
			< simulation->table.number_of_compiles_required)
			done = 0;
		pthread_mutex_unlock(&simulation->coders[i].state_mutex);
		i++;
	}
	return (done);
}

void *coder_routine(void *arg)
{
	t_coder *coder;

	coder = (t_coder *)arg;
	while (!simulation_finished(coder->sim)
		&& coder->compile_count < coder->sim->table.number_of_compiles_required)
	{
		compile(coder);
		if (simulation_finished(coder->sim))
			break ;
		debug(coder);
		if (simulation_finished(coder->sim))
			break ;
		refactor(coder);
	}
	return (NULL);
}

void *monitor_routine(void *arg)
{
	t_simulation *simulation;

	simulation = (t_simulation *)arg;
	while (!simulation_finished(simulation))
	{
		if (check_for_burnout(simulation))
		{
			stop_simulation(simulation);
			break ;
		}
		if (check_if_everyone_finished(simulation))
		{
			pthread_mutex_lock(&simulation->print_mutex);
			printf("[%6ld ms] all %d coders shipped %d compiles - simulation complete\n",
				get_time_ms() - simulation->start_time,
				simulation->table.number_of_coders,
				simulation->table.number_of_compiles_required);
			pthread_mutex_unlock(&simulation->print_mutex);
			stop_simulation(simulation);
			break ;
		}
		usleep(500);
	}
	return (NULL);
}

int init_dongles(t_simulation *simulation, t_table_config arguments)
{
	int i;

	i = 0;
	while (i < arguments.number_of_coders)
	{
		simulation->dongles[i].id = i;
		simulation->dongles[i].in_use = 0;
		simulation->dongles[i].cooldown_until = 0;
		simulation->dongles[i].queue.head = NULL;
		simulation->dongles[i].queue.tail = NULL;
		simulation->dongles[i].queue.size = 0;
		if (pthread_mutex_init(&simulation->dongles[i].mutex, NULL))
			return (1);
		if (pthread_cond_init(&simulation->dongles[i].cond, NULL))
			return (1);
		i++;
	}
	return (0);
}

int init_coders(t_simulation *simulation, t_table_config arguments)
{
	int n;
	int i;

	n = arguments.number_of_coders;
	i = 0;
	while (i < n)
	{
		simulation->coders[i].id = i;
		simulation->coders[i].compile_count = 0;
		simulation->coders[i].last_compile_start = simulation->start_time;
		simulation->coders[i].sim = simulation;
		simulation->coders[i].right = &simulation->dongles[i];
		simulation->coders[i].left = &simulation->dongles[(i - 1 + n) % n];
		if (pthread_mutex_init(&simulation->coders[i].state_mutex, NULL))
			return (1);
		i++;
	}
	return (0);
}

int initialize_simulation(t_simulation *simulation, t_table_config arguments)
{
	simulation->coders = (t_coder *)malloc(sizeof(t_coder)
			* arguments.number_of_coders);
	if (!simulation->coders)
	{
		fprintf(stderr, "Error: failed alocation of coders !\n");
		return (1);
	}
	simulation->dongles = (t_dongle *)malloc(sizeof(t_dongle)
			* arguments.number_of_coders);
	if (!simulation->dongles)
	{
		fprintf(stderr, "Error: failed alocation of dongles!\n");
		free(simulation->coders);
		return (1);
	}
	simulation->sim_ended = 0;
	simulation->start_time = get_time_ms();
	simulation->table = arguments;
	if (pthread_mutex_init(&simulation->stop_mutex, NULL) != 0)
		return (1);
	if (pthread_mutex_init(&simulation->print_mutex, NULL) != 0)
		return (1);
	if (pthread_mutex_init(&simulation->sim_mutex, NULL) != 0)
		return (1);
	if (pthread_mutex_init(&simulation->msg_mutex, NULL) != 0)
		return (1);
	if (init_dongles(simulation, arguments))
	{
		fprintf(stderr, "Error: failed initialization of dongles!\n");
		return (1);
	}
	if (init_coders(simulation, arguments))
	{
		fprintf(stderr, "Error: failed initialization of coders!\n");
		return (1);
	}
	if (pthread_create(&simulation->monitor, NULL, monitor_routine, simulation) != 0)
	{
		fprintf(stderr, "Error: failed to create monitor thread!\n");
		return (1);
	}
	return (0);
}

int start_simulation(t_simulation *simulation)
{
	int i;
	int n;

	n = simulation->table.number_of_coders;
	i = 0;
	while (i < n)
	{
		if (pthread_create(&simulation->coders[i].thread, NULL,
				coder_routine, &simulation->coders[i]) != 0)
		{
			fprintf(stderr, "Error: failed to create coder thread %d\n", i);
			stop_simulation(simulation);
			return (1);
		}
		i++;
	}
	i = 0;
	while (i < n)
	{
		pthread_join(simulation->coders[i].thread, NULL);
		i++;
	}
	pthread_join(simulation->monitor, NULL);
	return (0);
}

void destroy_simulation(t_simulation *simulation)
{
	int i;

	i = 0;
	while (i < simulation->table.number_of_coders)
	{
		pthread_mutex_destroy(&simulation->dongles[i].mutex);
		pthread_cond_destroy(&simulation->dongles[i].cond);
		pthread_mutex_destroy(&simulation->coders[i].state_mutex);
		i++;
	}
	pthread_mutex_destroy(&simulation->stop_mutex);
	pthread_mutex_destroy(&simulation->print_mutex);
	pthread_mutex_destroy(&simulation->sim_mutex);
	pthread_mutex_destroy(&simulation->msg_mutex);
	free(simulation->coders);
	free(simulation->dongles);
}
