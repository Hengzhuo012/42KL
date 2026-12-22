/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   simulation.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: zheng <zheng@student.42kl.edu.my>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/14 13:35:34 by zheng             #+#    #+#             */
/*   Updated: 2026/12/14 17:55:28 by zheng            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "simulation.h"

static void	destroy_mutex_and_free(t_dongle *dongles, int size)
{
	int	i;

	i = 0;
	while (i < size)
	{
		pthread_mutex_destroy(&dongles[i].mutex);
		i++;
	}
	free(dongles);
}

static int	initialise_coders(t_simulation *simulation, t_coder *coders, int size)
{
	struct timeval	simulation_start_time;
	int				i;

	if (gettimeofday(&simulation_start_time, NULL) != 0)
		return (1);
	i = 0;
	while (i < size)
	{
		coders[i].number = i + 1;
		coders[i].compilation_completed = 0;
		coders[i].last_compile_start = simulation_start_time;
		coders[i].simulation = simulation;
		coders[i].coder_phase = CODER_PHASE_REFACTORING;
		if (i == 0)
			coders[i].left = &simulation->dongles[size - 1];
		else
			coders[i].left = &simulation->dongles[i - 1];
		coders[i].right = &simulation->dongles[i];
		i++;
	}
	return (0);
}

static int	initialise_dongles(t_dongle *dongles, int size)
{
	int	i;
	int	j;

	i = 0;
	while (i < size)
	{
		if (pthread_mutex_init(&dongles[i].mutex, NULL) != 0)
		{
			j = i - 1;
			while (j >= 0)
			{
				pthread_mutex_destroy(&dongles[j].mutex);
				j--;
			}
			return (1);
		}
		i++;
	}
	return (0);
}

static int	initialise_coder_array(t_simulation *simulation)
{
	simulation->coders = malloc(simulation->args.number_of_coders
			* sizeof(t_coder));
	if (!simulation->coders)
	{
		destroy_mutex_and_free(simulation->dongles,
			simulation->args.number_of_coders);
		return (1);
	}
	if (initialise_coders(simulation, simulation->coders,
			simulation->args.number_of_coders) != 0)
	{
		free(simulation->coders);
		destroy_mutex_and_free(simulation->dongles,
			simulation->args.number_of_coders);
		return (1);
	}
	return (0);
}

int	initialise_simulation(int argc, char **argv, t_simulation *simulation)
{
	simulation->total_compilation_completed = 0;
	if (parse_arguments(argc, argv, &simulation->args) != 0)
		return (1);
	simulation->dongles = malloc(simulation->args.number_of_coders
			* sizeof(t_dongle));
	if (!simulation->dongles)
		return (1);
	if (initialise_dongles(simulation->dongles,
			simulation->args.number_of_coders) != 0)
	{
		free(simulation->dongles);
		return (1);
	}
	if (initialise_coder_array(simulation) != 0)
		return (1);
	return (0);
}
