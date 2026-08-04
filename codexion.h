/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   codexion.h                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: achahi <achahi@student.1337.ma>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/08/04 11:05:25 by achahi            #+#    #+#             */
/*   Updated: 2026/08/04 18:40:48 by achahi           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */


#ifndef CODEXION_H
# define CODEXION_H

# include <pthread.h>
# include <stdio.h>
# include <stdlib.h>
# include <string.h>
# include <sys/time.h>
# include <unistd.h>

# ifndef CODER_MAX
#  define CODER_MAX 300
# endif

typedef enum s_scheduler
{
	SCHE_FIFO,
	SCHE_EDF
}	t_scheduler;

typedef struct s_coder	t_coder;

typedef struct s_candidate_coder
{
	int					coder_id;
	long long			priority;
}						t_candidate_coder;

typedef struct s_queue
{
	t_candidate_coder	requests[2];
	int					size;
}						t_queue;

typedef struct s_dongle
{
	long long			available_at_ms;
	int					is_taken;
	pthread_mutex_t		lock;
	pthread_cond_t		dongle_cond_wait;
	t_queue				waiting_queue;
}						t_dongle;

typedef struct s_data
{
	int					num_coders;
	long long			time_to_burnout;
	long long			time_to_compile;
	long long			time_to_debug;
	long long			time_to_refactor;
	int					num_compiles_req;
	int					dongle_cooldown;
	t_scheduler			scheduler;
	long long			start_time;
	int					end_program;
	t_dongle			*dongles;
	t_coder				*coders;
	pthread_mutex_t		msg_mutex;
	pthread_mutex_t		sim_mutex;
}						t_data;

typedef struct s_coder
{
	int					coder_id;
	int					number_of_compiling;
	long long			last_compile_time;
	int					fully_compilled;
	pthread_t			thread;
	pthread_mutex_t		coder_lock;
	t_data				*data;
	t_dongle			*right_dongle;
	t_dongle			*left_dongle;
}						t_coder;

// Parsing
int						parse_arguments(t_data *data, char **args);

// init.c
int						init_simulation_data(t_data *data);
int						cleanup_simulation_data(t_data *data);

// actions.c
void					take_dongles(t_coder *coder);
void					release_dongles(t_coder *coder);
void					coder_compile(t_coder *coder);
void					coder_debug_refactor(t_coder *coder);

// scheduler.c
void					queue_push(t_queue *q, int coder_id,
							long long priority);
void					queue_pop(t_queue *q, int coder_id);

// monitor.c
void					monitor_routine(t_data *data);

// routine.c
void					*coder_routine(void *arg);
int						is_coder_done(t_coder *coder);
int						get_sim_finish(t_data *data);

// Utils
long long				get_current_time(void);
void					custom_sleep(long long time_in_ms, t_data *data);
void					print_log(t_coder *coder, char *status);
long long				get_priority(t_coder *coder);

// Threads
int						create_threads(t_data *data);
int						join_threads(t_data *data);

#endif
