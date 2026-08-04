/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parser.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: achahi <achahi@student.1337.ma>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/08/04 11:06:20 by achahi            #+#    #+#             */
/*   Updated: 2026/08/04 20:38:10 by achahi           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

#include "codexion.h"

int	ft_isdigit(const char *s)
{
	int i = 0;
	if (!s || !*s)
		return 0;
	while (s[i]){
		if (s[i] < '0' || s[i] > '9')
			return (0);
		i++;
	}
	return (1);
}

int check_argc(int argc)
{
    if (argc != 9)
    {
        fprintf(stderr, "Error: expected 8 arguments, got %d\n", argc - 1);
		exit(EXIT_FAILURE);
    }
    return (1);
}

t_scheduler check_scheduler (char *s)
{
	if (!s || !*s)
	{
		fprintf(stderr, "Error: scheduler cannot be empty\n");
		exit(EXIT_FAILURE);
	}
	if (strcmp(s, "fifo") == 0)
        return SCHE_FIFO;
    if (strcmp(s, "edf") == 0){
        return SCHE_EDF;
	}
	fprintf(stderr, "Error: %s invalide scheduler\n", s);
		exit(EXIT_FAILURE);
}

int exit_error(char *message, char *place_holder)
{
	fprintf(stderr, "Error: %s %s", place_holder, message);
	exit(EXIT_FAILURE);
}

int check_positive_int(char *s, char *place_holder, int zero_allowed)
{
	size_t num = 0;
	int negative = 0;

	if (!s || !*s)
		exit_error("cannot be empty\n",  place_holder);
	if (s[0] == '-'){
		s += 1;
		negative = 1;
	}
	if (negative)
		exit_error("cannot be negative\n", place_holder);
	if (!ft_isdigit(s))
		exit_error("support only numbers\n", place_holder);
	if (negative)
		exit_error("s cannot be negative!\n", place_holder);
	num = atoi(s);
	if (num > 2147483648 || strlen(s) > 10)
		exit_error("nannot be more than INT_MAX!\n", place_holder);
	if (num == 0 && !zero_allowed)
		exit_error("Error: %s should be > 0\n", place_holder);
	return num;
}

int	parse_arguments(t_data *data, char **args)
{
	data->num_coders = check_positive_int(args[1], "number_of_coders", 0);
	data->time_to_burnout = check_positive_int(args[2], "time_to_burnout", 0);
	data->time_to_compile = check_positive_int(args[3], "time_to_compile", 0);
	data->time_to_debug = check_positive_int(args[4], "time_to_debug", 1);
	data->time_to_refactor =  check_positive_int(args[5], "time_to_refactor", 1);
	data->num_compiles_req = check_positive_int(args[6], "number_of_compiles_required", 0);
	data->dongle_cooldown = check_positive_int(args[7], "dongle_cooldown", 1);
	data->scheduler = check_scheduler(args[8]);
	if (data->num_coders > CODER_MAX)
	{
		fprintf(stderr, "Error: number of coders exide the maximum (300)\n");
		exit(EXIT_FAILURE);
	}

	return (0);
}
