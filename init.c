/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: achahi <achahi@student.1337.ma>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/08/04 11:06:11 by achahi            #+#    #+#             */
/*   Updated: 2026/08/04 18:03:12 by achahi           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

static void	assign_dongles(t_data *data, int position)
{
	t_dongle	*right_dongle;
	t_dongle	*left_dongle;

	right_dongle = &data->dongles[position];
	left_dongle = &data->dongles[(position + 1) % data->num_coders];
	if (data->coders[position].coder_id % 2 == 0)
	{
		data->coders[position].right_dongle = right_dongle;
		data->coders[position].left_dongle = left_dongle;
	}
	else
	{
		data->coders[position].right_dongle = left_dongle;
		data->coders[position].left_dongle = right_dongle;
	}
}

static void	fill_coder_info(t_data *data)
{
	int	i;

	i = 0;
	while (i < data->num_coders)
	{
		data->coders[i].coder_id = i + 1;
		data->coders[i].data = data;
		data->coders[i].fully_compilled = 0;
		data->coders[i].number_of_compiling = 0;
		data->coders[i].last_compile_time = get_current_time();
		pthread_mutex_init(&data->coders[i].coder_lock, NULL);
		assign_dongles(data, i);
		i++;
	}
}

int	init_simulation_data(t_data *data)
{
	int	i;

	data->dongles = malloc(sizeof(t_dongle) * data->num_coders);
	data->coders = malloc(sizeof(t_coder) * data->num_coders);
	data->end_program = 0;
	data->start_time = get_current_time();
	if (!data->dongles || !data->coders)
		return (1);
	i = 0;
	pthread_mutex_init(&data->sim_mutex, NULL);
	pthread_mutex_init(&data->msg_mutex, NULL);
	while (i < data->num_coders)
	{
		pthread_mutex_init(&data->dongles[i].lock, NULL);
		pthread_cond_init(&data->dongles[i].dongle_cond_wait, NULL);
		data->dongles[i].is_taken = 0;
		data->dongles[i].waiting_queue.size = 0;
		data->dongles[i].available_at_ms = 0;
		i++;
	}
	fill_coder_info(data);
	return (0);
}

int	cleanup_simulation_data(t_data *data)
{
	int	i;

	i = 0;
	while (i < data->num_coders)
	{
		pthread_mutex_destroy(&data->dongles[i].lock);
		pthread_cond_destroy(&data->dongles[i].dongle_cond_wait);
		pthread_mutex_destroy(&data->coders[i].coder_lock);
		i++;
	}
	pthread_mutex_destroy(&data->msg_mutex);
	pthread_mutex_destroy(&data->sim_mutex);
	free(data->coders);
	data->coders = NULL;
	free(data->dongles);
	data->dongles = NULL;
	return (0);
}
