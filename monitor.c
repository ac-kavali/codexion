/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   monitor.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: achahi <achahi@student.1337.ma>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/08/04 11:06:43 by achahi            #+#    #+#             */
/*   Updated: 2026/08/04 18:03:17 by achahi           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

static int	check_burnout(t_data *data)
{
	int			i;
	long long	elapsed;

	i = 0;
	while (i < data->num_coders)
	{
		pthread_mutex_lock(&data->coders[i].coder_lock);
		if (data->coders[i].fully_compilled)
		{
			pthread_mutex_unlock(&data->coders[i].coder_lock);
			i++;
			continue ;
		}
		elapsed = get_current_time() - data->coders[i].last_compile_time;
		pthread_mutex_unlock(&data->coders[i].coder_lock);
		if (elapsed >= data->time_to_burnout)
		{
			pthread_mutex_lock(&data->sim_mutex);
			data->end_program = 1;
			pthread_mutex_unlock(&data->sim_mutex);
			pthread_mutex_lock(&data->msg_mutex);
			printf("%lld %d %s\n", get_current_time() - data->start_time,
				data->coders[i].coder_id, "burned out");
			pthread_mutex_unlock(&data->msg_mutex);
			return (1);
		}
		i++;
	}
	return (0);
}

static int	check_all_done(t_data *data)
{
	int	i;

	i = 0;
	while (i < data->num_coders)
	{
		pthread_mutex_lock(&data->coders[i].coder_lock);
		if (!data->coders[i].fully_compilled)
		{
			pthread_mutex_unlock(&data->coders[i].coder_lock);
			return (0);
		}
		pthread_mutex_unlock(&data->coders[i].coder_lock);
		i++;
	}
	pthread_mutex_lock(&data->sim_mutex);
	data->end_program = 1;
	pthread_mutex_unlock(&data->sim_mutex);
	return (1);
}

void	monitor_routine(t_data *data)
{
	int	i;

	while (1)
	{
		if (check_burnout(data))
			break ;
		if (check_all_done(data))
			break ;
		usleep(500);
	}
	i = 0;
	while (i < data->num_coders)
	{
		pthread_mutex_lock(&data->dongles[i].lock);
		pthread_cond_broadcast(&data->dongles[i].dongle_cond_wait);
		pthread_mutex_unlock(&data->dongles[i].lock);
		i++;
	}
	return ;
}
