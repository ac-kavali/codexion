/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   routine.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sksioui <sksioui@student.1337.ma>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/07 22:45:31 by sksioui           #+#    #+#             */
/*   Updated: 2026/03/30 13:38:28 by sksioui          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

int	get_sim_finish(t_data *data)
{
	int	val;

	pthread_mutex_lock(&data->sim_mutex);
	val = data->end_program;
	pthread_mutex_unlock(&data->sim_mutex);
	return (val);
}

int	is_coder_done(t_coder *coder)
{
	int	val;

	pthread_mutex_lock(&coder->coder_lock);
	val = coder->is_done;
	pthread_mutex_unlock(&coder->coder_lock);
	return (val);
}

void	*coder_routine(void *arg)
{
	t_coder	*coder;

	coder = (t_coder *)arg;
	if (coder->data->num_coders == 1)
	{
		take_dongles(coder);
		custom_sleep(coder->data->time_to_burnout, coder->data);
		return (NULL);
	}
	while (!get_sim_finish(coder->data) && !is_coder_done(coder))
	{
		take_dongles(coder);
		coder_compile(coder);
		release_dongles(coder);
		if (coder->number_of_compiling == coder->data->num_compiles_req)
		{
			pthread_mutex_lock(&coder->coder_lock);
			coder->is_done = 1;
			pthread_mutex_unlock(&coder->coder_lock);
			break ;
		}
		coder_debug_refactor(coder);
	}
	return (NULL);
}
