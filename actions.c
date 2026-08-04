/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   actions.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: achahi <achahi@student.1337.ma>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/08/04 11:05:53 by achahi            #+#    #+#             */
/*   Updated: 2026/08/04 20:11:31 by achahi           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

static void	take_dongle(t_coder *coder, t_dongle *dongle)
{
	struct timespec	time_wait;

	pthread_mutex_lock(&dongle->lock);
	queue_push(&dongle->waiting_queue, coder->coder_id, get_priority(coder));
	while (dongle->is_taken || get_current_time() < dongle->available_at_ms    // check if the dongle is taken or in cooldown
		|| dongle->waiting_queue.requests[0].coder_id != coder->coder_id)
	{
		if (get_sim_finish(coder->data))													//if the simulation finished return
		{
			pthread_mutex_unlock(&dongle->lock);                // unlock the dongle to safely distroy it.
			return ;
		}
		time_wait.tv_sec = dongle->available_at_ms / 1000;    // 10002343ms = 10002s + 343 x 1^6 us
		time_wait.tv_nsec = (dongle->available_at_ms % 1000) * 1000000;
		pthread_cond_timedwait(&dongle->dongle_cond_wait, &dongle->lock, &time_wait);    //this will stop the thread till other one signal it or the time_white finish
		if (coder->data->end_program)
		{
			pthread_mutex_unlock(&dongle->lock);
			return ;
		}
	}
	queue_pop(&dongle->waiting_queue, coder->coder_id);
	dongle->is_taken = 1;
	pthread_mutex_unlock(&dongle->lock);
	print_log(coder, "dongle");
}

void	take_dongles(t_coder *coder)
{
	if (coder->data->num_coders == 1)
	{
		take_dongle(coder, coder->right_dongle);
		return ;
	}

	take_dongle(coder, coder->right_dongle);
	take_dongle(coder, coder->left_dongle);
}

void	release_dongles(t_coder *coder)
{
	pthread_mutex_lock(&coder->right_dongle->lock);
	coder->right_dongle->is_taken = 0;
	coder->right_dongle->available_at_ms = get_current_time()
		+ coder->data->dongle_cooldown;
	pthread_cond_broadcast(&coder->right_dongle->dongle_cond_wait);
	pthread_mutex_unlock(&coder->right_dongle->lock);
	pthread_mutex_lock(&coder->left_dongle->lock);
	coder->left_dongle->is_taken = 0;
	coder->left_dongle->available_at_ms = get_current_time()
		+ coder->data->dongle_cooldown;
	pthread_cond_broadcast(&coder->left_dongle->dongle_cond_wait);
	pthread_mutex_unlock(&coder->left_dongle->lock);
}

void	coder_compile(t_coder *coder)
{
	pthread_mutex_lock(&coder->coder_lock);
	coder->last_compile_time = get_current_time();
	coder->number_of_compiling++;
	pthread_mutex_unlock(&coder->coder_lock);
	print_log(coder, "compile");
	custom_sleep(coder->data->time_to_compile, coder->data);
}

void	coder_debug_refactor(t_coder *coder)
{
	print_log(coder, "debug");
	custom_sleep(coder->data->time_to_debug, coder->data);
	print_log(coder, "refactor");
	custom_sleep(coder->data->time_to_refactor, coder->data);
}
