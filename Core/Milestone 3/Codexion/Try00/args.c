/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   args.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: zheng <zheng@student.42kl.edu.my>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/09 15:28:05 by zheng             #+#    #+#             */
/*   Updated: 2026/12/09 15:39:34 by zheng            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "header.h"

t_args	load_arguments(char **argv)
{
	t_args	args;

	args.number_of_coders = atoi(argv[1]);
	args.time_to_burnout = atoi(argv[2]);
	args.time_to_compile = atoi(argv[3]);
	args.time_to_debug = atoi(argv[4]);
	args.time_to_refactor = atoi(argv[5]);
	args.number_of_compiles_required = atoi(argv[6]);
	args.dongle_cooldown = atoi(argv[7]);
	if (!strcmp(argv[8], "fifo"))
		args.scheduler = FIFO;
	else if (!strcmp(argv[8], "EDF"))
		args.scheduler = EDF;
	return (args);
}
