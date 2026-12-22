/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   args.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: zheng <zheng@student.42kl.edu.my>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/09 15:28:05 by zheng             #+#    #+#             */
<<<<<<< HEAD
/*   Updated: 2026/12/14 02:47:40 by zheng            ###   ########.fr       */
=======
/*   Updated: 2026/12/09 15:40:02 by zheng            ###   ########.fr       */
>>>>>>> 07d709cca4e56ecbb451ce5458cc007cdc5ac5ed
/*                                                                            */
/* ************************************************************************** */

#include "header.h"
#include "args.h"

static int	get_positive_integer_strict(char *str, int min_value)
{
	int	value;
	int	digit;
	int	i;

	if (!str || !str[0])
		return (-1);
	value = 0;
	i = 0;
	while (str[i])
	{
		if (!(str[i] >= '0' && str[i] <= '9'))
			return (-1);
		else
		{
			digit = str[i] - '0';
			if (value > 214748364
				|| (value == 214748364 && digit > 7))
				return (-1);
			value = value * 10 + digit;
		}
		i++;
	}
	if (value < min_value)
		return (-1);
	return (value);
}

static int	get_args_array(char **argv, int *args_array)
{
	int	min_value;
	int	current_value;
	int	i;

	i = 0;
	while (i < 7)
	{
		min_value = 1;
		if (i == 6)
			min_value = 0;
		current_value = get_positive_integer_strict(argv[i + 1],
				min_value);
		if (current_value == -1)
			return (1);
		args_array[i] = current_value;
		i++;
	}
	return (0);
}

static t_scheduler	parse_scheduler(char *str)
{
	if (!strcmp(str, "fifo"))
		return (FIFO);
	else if (!strcmp(str, "edf"))
		return (EDF);
	return (INVALID_SCHEDULER);
}

int	parse_arguments(int argc, char **argv, t_args *args)
{
	int			args_array[7];
	t_scheduler	scheduler;

	if (argc != 9 || !args)
		return (1);
	if (get_args_array(argv, args_array) != 0)
		return (1);
	scheduler = parse_scheduler(argv[8]);
	if (scheduler == INVALID_SCHEDULER)
		return (1);
	else
		args->scheduler = scheduler;
	args->number_of_coders = args_array[0];
	args->time_to_burnout = args_array[1];
	args->time_to_compile = args_array[2];
	args->time_to_debug = args_array[3];
	args->time_to_refactor = args_array[4];
	args->number_of_compiles_required = args_array[5];
	args->dongle_cooldown = args_array[6];
	return (0);
}
