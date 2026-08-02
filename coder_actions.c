#include "codexion.h"

void print_status(t_coder *coder, const char *msg)
{
	pthread_mutex_lock(&coder->sim->print_mutex);
	printf("[%6ld ms] coder %d %s\n",
		get_time_ms() - coder->sim->start_time, coder->id, msg);
	pthread_mutex_unlock(&coder->sim->print_mutex);
}

/* sleeps in small chunks so we notice quickly if the sim ends mid-sleep */
void interruptible_sleep(t_simulation *sim, long ms)
{
	long end;

	end = get_time_ms() + ms;
	while (get_time_ms() < end && !simulation_finished(sim))
		usleep(500);
}

void refactor(t_coder *coder)
{
	print_status(coder, "is refactoring");
	interruptible_sleep(coder->sim, coder->sim->table.time_to_refactor);
}

void debug(t_coder *coder)
{
	print_status(coder, "is debugging");
	interruptible_sleep(coder->sim, coder->sim->table.time_to_debug);
}

void compile(t_coder *coder)
{
	if (!acquire_dongles(coder))
		return ;
	pthread_mutex_lock(&coder->state_mutex);
	coder->last_compile_start = get_time_ms();
	pthread_mutex_unlock(&coder->state_mutex);
	print_status(coder, "is compiling");
	interruptible_sleep(coder->sim, coder->sim->table.time_to_compile);
	pthread_mutex_lock(&coder->state_mutex);
	coder->compile_count++;
	pthread_mutex_unlock(&coder->state_mutex);
	release_dongles(coder);
}
