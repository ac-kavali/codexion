/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: achahi <achahi@student.1337.ma>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/08/04 11:06:53 by achahi            #+#    #+#             */
/*   Updated: 2026/08/04 11:06:53 by achahi           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */


#include "codexion.h"

int	main(int argc, char **argv)
{
	t_data	data;

	if (argc != 9)
	{
		fprintf(stderr, "Read README to know how to run the program.");
		return (1);
	}
	if (parse_arguments(&data, argv))
	{
		fprintf(stderr, "Error: Invalid arguments");
		return (1);
	}
	if (init_simulation_data(&data))
	{
		fprintf(stderr, "Error: Something wrong happens with allocation.");
		return (1);
	}
	if (!create_threads(&data))
		return (cleanup_simulation_data(&data), 1);
	monitor_routine(&data);
	if (!join_threads(&data))
		return (cleanup_simulation_data(&data), 1);
	cleanup_simulation_data(&data);
	return (0);
}
