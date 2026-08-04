/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   scheduler.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sksioui <sksioui@student.1337.ma>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/06 19:46:59 by sksioui           #+#    #+#             */
/*   Updated: 2026/03/31 09:26:10 by sksioui          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

void	swap_places(t_request *first, t_request *second)
{
	t_request	tmp;

	tmp = *first;
	*first = *second;
	*second = tmp;
}

void	queue_push(t_queue *q, int coder_id, long long priority)
{
	q->requests[q->size].coder_id = coder_id;
	q->requests[q->size].priority = priority;
	q->size++;
	if (q->size == 2)
	{
		if (q->requests[0].priority > q->requests[1].priority)
			swap_places(&q->requests[0], &q->requests[1]);
	}
}

void	queue_pop(t_queue *q, int coder_id)
{
	if (q->size == 2)
	{
		if (q->requests[0].coder_id == coder_id)
		{
			q->requests[0].coder_id = q->requests[1].coder_id;
			q->requests[0].priority = q->requests[1].priority;
		}
	}
	q->size--;
}
