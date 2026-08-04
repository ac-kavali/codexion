/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parser.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: achahi <achahi@student.1337.ma>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/08/04 11:06:20 by achahi            #+#    #+#             */
/*   Updated: 2026/08/04 11:06:20 by achahi           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

static int	parse_positive_int(char *str)
{
	long	res;
	int		i;

	if (!str || !str[0])
		return (-1);
	i = 0;
	res = 0;
	if (str[i] == '+')
		i++;
	while (str[i])
	{
		if (str[i] < '0' || str[i] > '9')
			return (-1);
		res = res * 10 + (str[i] - '0');
		if (res > 2147483647)
			return (-1);
		i++;
	}
	return ((int)res);
}

static int	validate_numbers(t_data *data)
{
	if (data->num_coders <= 0 || data->num_coders > CODER_MAX)
		return (1);
	if (data->time_to_burnout < 0 || data->time_to_compile < 0)
		return (1);
	if (data->time_to_debug < 0 || data->time_to_refactor < 0)
		return (1);
	if (data->num_compiles_req < 0)
		return (1);
	return (0);
}

int	parse_arguments(t_data *data, char **args)
{
	data->num_coders = parse_positive_int(args[1]);
	data->time_to_burnout = parse_positive_int(args[2]);
	data->time_to_compile = parse_positive_int(args[3]);
	data->time_to_debug = parse_positive_int(args[4]);
	data->time_to_refactor = parse_positive_int(args[5]);
	data->num_compiles_req = parse_positive_int(args[6]);
	data->dongle_cooldown = parse_positive_int(args[7]);
	if (validate_numbers(data))
		return (1);
	if (strcmp(args[8], "fifo") == 0)
		data->is_edf = 0;
	else if (strcmp(args[8], "edf") == 0)
		data->is_edf = 1;
	else
		return (1);
	return (0);
}
