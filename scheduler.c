#include "codexion.h"

long coder_deadline(t_coder *coder)
{
	return (coder->last_compile_start + coder->sim->table.time_to_burnout);
}

static t_queue_node *new_node(t_coder *coder)
{
	t_queue_node *node;

	node = malloc(sizeof(t_queue_node));
	node->coder = coder;
	node->next = NULL;
	return (node);
}

void queue_push_fifo(t_queue *q, t_coder *coder)
{
	t_queue_node *node;

	node = new_node(coder);
	if (q->tail)
		q->tail->next = node;
	else
		q->head = node;
	q->tail = node;
	q->size++;
}

void queue_push_edf(t_queue *q, t_coder *coder)
{
	t_queue_node *node;
	t_queue_node *prev;
	t_queue_node *cur;

	node = new_node(coder);
	if (!q->head || coder_deadline(coder) < coder_deadline(q->head->coder))
	{
		node->next = q->head;
		q->head = node;
		if (!q->tail)
			q->tail = node;
		q->size++;
		return ;
	}
	prev = q->head;
	cur = q->head->next;
	while (cur && coder_deadline(cur->coder) <= coder_deadline(coder))
	{
		prev = cur;
		cur = cur->next;
	}
	node->next = cur;
	prev->next = node;
	if (!cur)
		q->tail = node;
	q->size++;
}

void queue_remove(t_queue *q, t_coder *coder)
{
	t_queue_node *cur;
	t_queue_node *prev;

	prev = NULL;
	cur = q->head;
	while (cur)
	{
		if (cur->coder == coder)
		{
			if (prev)
				prev->next = cur->next;
			else
				q->head = cur->next;
			if (cur == q->tail)
				q->tail = prev;
			free(cur);
			q->size--;
			return ;
		}
		prev = cur;
		cur = cur->next;
	}
}

static int is_front(t_queue *q, t_coder *coder)
{
	return (q->head != NULL && q->head->coder == coder);
}

static int dongle_ready(t_dongle *d)
{
	return (!d->in_use && get_time_ms() >= d->cooldown_until);
}

int acquire_dongle(t_dongle *d, t_coder *coder)
{
	struct timespec	ts;

	pthread_mutex_lock(&d->mutex);
	if (coder->sim->table.scheduler == SCHE_FIFO)
		queue_push_fifo(&d->queue, coder);
	else
		queue_push_edf(&d->queue, coder);
	if (!(is_front(&d->queue, coder) && dongle_ready(d)))
	{
		pthread_mutex_lock(&coder->sim->print_mutex);
		printf("[%6ld ms] coder %d waiting for dongle %d (queue size %d, %s)\n",
			get_time_ms() - coder->sim->start_time, coder->id, d->id,
			d->queue.size, d->in_use ? "in use" : "cooling down");
		pthread_mutex_unlock(&coder->sim->print_mutex);
	}
	while (!(is_front(&d->queue, coder) && dongle_ready(d)))
	{
		if (simulation_finished(coder->sim))
		{
			queue_remove(&d->queue, coder);
			pthread_mutex_unlock(&d->mutex);
			return (0);
		}
		ms_to_timespec(get_time_ms() + 2, &ts);
		pthread_cond_timedwait(&d->cond, &d->mutex, &ts);
	}
	queue_remove(&d->queue, coder);
	d->in_use = 1;
	pthread_mutex_unlock(&d->mutex);
	return (1);
}

void release_dongle(t_dongle *d, long cooldown)
{
	pthread_mutex_lock(&d->mutex);
	d->in_use = 0;
	d->cooldown_until = get_time_ms() + cooldown;
	pthread_cond_broadcast(&d->cond);
	pthread_mutex_unlock(&d->mutex);
}

int acquire_dongles(t_coder *coder)
{
	t_dongle	*first;
	t_dongle	*second;

	if (coder->left->id < coder->right->id)
	{
		first = coder->left;
		second = coder->right;
	}
	else
	{
		first = coder->right;
		second = coder->left;
	}
	if (!acquire_dongle(first, coder))
		return (0);
	if (!acquire_dongle(second, coder))
	{
		release_dongle(first, coder->sim->table.dongle_cooldown);
		return (0);
	}
	printf("[%6ld ms] coder %d took the dongle %d and the dongle %d \n",
			get_time_ms() - coder->sim->start_time, coder->id, first->id, second->id);
	return (1);
}

void release_dongles(t_coder *coder)
{
	long cooldown;

	cooldown = coder->sim->table.dongle_cooldown;
	release_dongle(coder->left, cooldown);
	release_dongle(coder->right, cooldown);
}
