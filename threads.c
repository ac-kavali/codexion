/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   threads.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: achahi <achahi@student.1337.ma>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/08/04 11:05:43 by achahi            #+#    #+#             */
/*   Updated: 2026/08/04 11:05:43 by achahi           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

int	create_threads(t_data *data)
{
	int	i;

	i = 0;
	while (i < data->num_coders)
	{
		if (pthread_create(&data->coders[i].thread, NULL, coder_routine,
				&data->coders[i]) != 0)
		{
			pthread_mutex_lock(&data->sim_mutex);
			data->end_program = 1;
			pthread_mutex_unlock(&data->sim_mutex);
			i--;
			while (i >= 0)
			{
				pthread_join(data->coders[i].thread, NULL);
				i--;
			}
			return (0);
		}
		i++;
	}
	return (1);
}

int	join_threads(t_data *data)
{
	int		i;

	i = 0;
	while (i < data->num_coders)
	{
		if (pthread_join(data->coders[i].thread, NULL) != 0)
			return (0);
		i++;
	}
	return (1);
}
