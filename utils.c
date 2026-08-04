/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: achahi <achahi@student.1337.ma>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/08/04 11:06:28 by achahi            #+#    #+#             */
/*   Updated: 2026/08/04 18:00:27 by achahi           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

long long	get_current_time(void)
{
	struct timeval	tv;
	long long		time_in_ms;

	if (gettimeofday(&tv, NULL) == -1)
		return (-1);
	time_in_ms = (tv.tv_sec * 1000) + (tv.tv_usec / 1000);
	return (time_in_ms);
}

void	custom_sleep(long long stopwatch_time, t_data *data)     // just this functoin used to wait till the one coder burnout cause there is just one dongle
{
	long long	stop;

	stop = get_current_time() + stopwatch_time;
	while (get_current_time() < stop)
	{
		if (get_sim_finish(data))
			return ;
		usleep(500);
	}
}

void	print_log(t_coder *coder, char *status)
{
	long long	elapsed;

	elapsed = get_current_time() - coder->data->start_time;
	pthread_mutex_lock(&coder->data->msg_mutex);
	if (get_sim_finish(coder->data))
	{
		pthread_mutex_unlock(&coder->data->msg_mutex);
		return ;
	}
	if (!strcmp(status, "dongle"))
		printf("%lld %d %s\n", elapsed, coder->coder_id, "has taken a dongle");
	else if (!strcmp(status, "compile"))
		printf("%lld %d %s\n", elapsed, coder->coder_id, "is compiling");
	else if (!strcmp(status, "debug"))
		printf("%lld %d %s\n", elapsed, coder->coder_id, "is debugging");
	else if (!strcmp(status, "refactor"))
		printf("%lld %d %s\n", elapsed, coder->coder_id, "is refactoring");
	pthread_mutex_unlock(&coder->data->msg_mutex);
}

long long	get_priority(t_coder *coder)
{
	long long	priority;

	if (coder->data->scheduler == SCHE_FIFO)
	{
		pthread_mutex_lock(&coder->coder_lock);
		priority = coder->last_compile_time + coder->data->time_to_burnout;
		pthread_mutex_unlock(&coder->coder_lock);
	}
	else
		priority = get_current_time();
	return (priority);
}
