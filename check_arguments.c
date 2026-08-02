/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   check_arguments.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: achahi <achahi@student.1337.ma>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/07/30 16:17:17 by achahi            #+#    #+#             */
/*   Updated: 2026/08/02 16:44:33 by achahi           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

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

int check_positive_int(char *s, char *place_holder, int zero_allowed)
{
	int i = 0;
	int num = 0;
	int n;
	int negative = 0;

	if (!s || !*s)
	{
		fprintf(stderr, "Error: %s cannot be empty\n", place_holder);
		exit(EXIT_FAILURE);
	}
	if (s[0] == '-'){
		s += 1;
		negative = 1;
	}
	if (!ft_isdigit(s))
	{
		fprintf(stderr, "Error: %s support only numbers\n", place_holder);
		exit(EXIT_FAILURE);
	}
	if (negative)
	{
		fprintf(stderr, "Error: %s cannot be negative!\n", place_holder);
		exit(EXIT_FAILURE);
	}
	while (s[i])
	{
		n = s[i] - '0';
		num = (num * 10) + n;
		i++;
	}
	if (num == 0 && !zero_allowed){
		fprintf(stderr, "Error: %s should be > 0\n", place_holder);
		exit(EXIT_FAILURE);
	}
	return num;
}


t_table_config get_valide_arguments (int argc, char **argv){

	check_argc(argc);
	t_table_config arguments;
	arguments.number_of_coders = check_positive_int(argv[1], "number_of_coders", 0);
	arguments.time_to_burnout = check_positive_int(argv[2], "time_to_burnout", 0);
	arguments.time_to_compile = check_positive_int(argv[3], "time_to_compile", 0);
	arguments.time_to_debug = check_positive_int(argv[4], "time_to_debug", 1);
	arguments.time_to_refactor = check_positive_int(argv[5], "time_to_refactor", 1);
	arguments.number_of_compiles_required = check_positive_int(argv[6], "number_of_compiles_required", 0);
	arguments.dongle_cooldown =  check_positive_int(argv[7], "dongle_cooldown", 1);
	arguments.scheduler = check_scheduler(argv[8]);
	return arguments ;
}
