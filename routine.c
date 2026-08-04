/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   routine.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: achahi <achahi@student.1337.ma>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/08/04 13:31:02 by achahi            #+#    #+#             */
/*   Updated: 2026/08/04 14:57:08 by achahi           ###   ########.fr       */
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
	val = coder->fully_compilled;
	pthread_mutex_unlock(&coder->coder_lock);
	return (val);
}

void	*coder_routine(void *arg)
{
	t_coder	*coder;

	coder = (t_coder *)arg;                     // converting the arguments from (void *) to (t_coder *)
	if (coder->data->num_coders == 1)			// special case if there is just one coder
	{
		take_dongles(coder);					// give it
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
			coder->fully_compilled = 1;
			pthread_mutex_unlock(&coder->coder_lock);
			break ;
		}
		coder_debug_refactor(coder);
	}
	return (NULL);
}
