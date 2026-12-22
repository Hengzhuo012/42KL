/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: zheng <zheng@student.42kl.edu.my>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/09 12:58:42 by zheng             #+#    #+#             */
<<<<<<< HEAD
/*   Updated: 2026/12/14 15:17:07 by zheng            ###   ########.fr       */
=======
/*   Updated: 2026/12/09 15:40:02 by zheng            ###   ########.fr       */
>>>>>>> 07d709cca4e56ecbb451ce5458cc007cdc5ac5ed
/*                                                                            */
/* ************************************************************************** */

#include "header.h"
#include "args.h"
#include "simulation.h"

static void	free_simulation(t_simulation *simulation)
{
	int	i;

	i = 0;
	free(simulation->coders);
	while (i < simulation->args.number_of_coders)
	{
		pthread_mutex_destroy(&simulation->dongles[i].mutex);
		i++;
	}
	free(simulation->dongles);
}

int	main(int argc, char **argv)
{
	t_simulation	simulation;

	if (initialise_simulation(argc, argv, &simulation) != 0)
		return (1);
	free_simulation(&simulation);
	return (0);
}
