/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   codexion.h                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: achahi <achahi@student.1337.ma>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/08/02 18:13:05 by achahi            #+#    #+#             */
/*   Updated: 2026/08/02 18:13:06 by achahi           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef CODEXION_H
# define CODEXION_H

# include <stdlib.h>
# include <sys/time.h>
# include <unistd.h>
# include <stdio.h>
# include <string.h>
# include <pthread.h>
# include <time.h>

typedef enum s_scheduler
{
	SCHE_FIFO,
	SCHE_EDF
}	t_scheduler;

/* forward declare so struct s_coder can be referenced before it exists */
typedef struct s_coder t_coder;

typedef struct s_queue_node
{
	t_coder				*coder;
	struct s_queue_node	*next;
}	t_queue_node;

typedef struct s_queue
{
	t_queue_node	*head;
	t_queue_node	*tail;
	int				size;
}	t_queue;

typedef struct r_table_config
{
	int 				number_of_coders;
	long 				time_to_burnout;
	long 				time_to_compile;
	long				time_to_debug;
	long 				time_to_refactor;
	int					number_of_compiles_required;
	long 				dongle_cooldown;
	t_scheduler 		scheduler;
}	t_table_config;

typedef struct s_dongle
{
	int             	id;                 // Which dongle is this?
	pthread_mutex_t 	mutex;              // Protects the dongle's state
	pthread_cond_t  	cond;               // Lets threads wait efficiently
	long            	cooldown_until;     // When it can be used again
	int            		in_use;             // 0 = free, 1 = occupied
	t_queue				queue;              // coders waiting for this dongle
}	t_dongle;

struct s_coder
{
	int					id;
	pthread_t			thread;
	t_dongle			*left;
	t_dongle			*right;
	long				last_compile_start;
	int					compile_count;
	pthread_mutex_t		state_mutex;
	struct s_simulation	*sim;
};

typedef struct s_simulation
{
	t_table_config		table;
	t_dongle			*dongles;
	t_coder				*coders;
	pthread_t			monitor;
	long				start_time;
	int					sim_ended;
	pthread_mutex_t		stop_mutex;
	pthread_mutex_t		print_mutex;
	pthread_mutex_t		sim_mutex;
	pthread_mutex_t		msg_mutex;
}	t_simulation;

/* check_arguments.c */
t_table_config	get_valide_arguments (int argc, char **argv);
int				check_positive_int(char *s, char *place_holder, int zero_allowed);
t_scheduler		check_scheduler (char *s);
int				check_argc(int argc);
int				ft_isdigit(const char *s);

/* utils.c */
long	get_time_ms(void);
void	ms_to_timespec(long target_ms, struct timespec *ts);

/* simulation.c */
int		initialize_simulation(t_simulation *simulation, t_table_config arguments);
int		start_simulation(t_simulation *simulation);
void	destroy_simulation(t_simulation *simulation);
int		simulation_finished(t_simulation *simulation);
void	stop_simulation(t_simulation *simulation);
void	*coder_routine(void *arg);
void	*monitor_routine(void *arg);
int		check_for_burnout(t_simulation *simulation);
int		check_if_everyone_finished(t_simulation *simulation);

/* scheduler.c */
void	queue_push_fifo(t_queue *q, t_coder *coder);
void	queue_push_edf(t_queue *q, t_coder *coder);
void	queue_remove(t_queue *q, t_coder *coder);
long	coder_deadline(t_coder *coder);
int		acquire_dongle(t_dongle *d, t_coder *coder);
void	release_dongle(t_dongle *d, long cooldown);
int		acquire_dongles(t_coder *coder);
void	release_dongles(t_coder *coder);

/* coder_actions.c */
void	print_status(t_coder *coder, const char *msg);
void	compile(t_coder *coder);
void	debug(t_coder *coder);
void	refactor(t_coder *coder);
void	interruptible_sleep(t_simulation *sim, long ms);

#endif
