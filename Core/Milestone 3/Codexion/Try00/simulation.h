/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   simulation.h                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: zheng <zheng@student.42kl.edu.my>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/14 14:02:03 by zheng             #+#    #+#             */
/*   Updated: 2026/12/14 17:55:21 by zheng            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef SIMULATION_H
# define SIMULATION_H

# include "header.h"
# include "args.h"

typedef struct s_dongle
{
	pthread_mutex_t	mutex;
}	t_dongle;

typedef enum e_coder_phase
{
	CODER_PHASE_REFACTORING,
	CODER_PHASE_COMPILING,
	CODER_PHASE_DEBUGGING
} t_coder_phase;

typedef struct s_simulation	t_simulation;

typedef struct s_coder
{
	int				number;
	int				compilation_completed;
	struct timeval	last_compile_start;
	pthread_t		pthread;
	t_coder_phase	coder_phase;
	t_dongle		*left;
	t_dongle		*right;
	t_simulation	*simulation;
}	t_coder;

typedef struct s_simulation
{
	int			total_compilation_completed;
	t_args		args;
	t_coder		*coders;
	t_dongle	*dongles;
}	t_simulation;

int	initialise_simulation(int argc, char **argv, t_simulation *simulation);

#endif