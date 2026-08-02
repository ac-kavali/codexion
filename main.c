/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: achahi <achahi@student.1337.ma>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/08/02 18:14:06 by achahi            #+#    #+#             */
/*   Updated: 2026/08/02 18:14:07 by achahi           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

int main(int argc, char **argv){
	t_simulation simulation;
	t_table_config arguments = get_valide_arguments(argc, argv);
	printf("Number of coders: %d\n", arguments.number_of_coders);
	printf("time to burnout: %ld\n", arguments.time_to_burnout);
	printf("time to compile: %ld\n", arguments.time_to_compile );
	printf("time to debug: %ld\n", arguments.time_to_debug);
	printf("time to refactor:%ld\n", arguments.time_to_refactor);
	printf("number of required compiles: %d\n", arguments.number_of_compiles_required);
	printf("dongle cooldown: %ld\n", arguments.dongle_cooldown);
	if (arguments.scheduler == SCHE_FIFO)
	{
	    printf("Using FIFO\n");
	}
	else if (arguments.scheduler == SCHE_EDF)
	{
	    printf("Using EDF\n");
	}

	if (initialize_simulation(&simulation, arguments)){
    	return (EXIT_FAILURE);
	}

	if (start_simulation(&simulation)) {
		destroy_simulation(&simulation);
		return (EXIT_FAILURE);
	}

	destroy_simulation(&simulation);
	return 0;
}
