/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mleineku <mleineku@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/30 18:08:47 by mleineku          #+#    #+#             */
/*   Updated: 2025/07/04 03:32:20 by mleineku         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

int	main(int ac, char **av)
{
	t_data		data;
	pthread_t	monitor;
	int			i;

	i = 0;
	if (init_all(&data, ac, av) != 0)
		return (1);
	while (i < data.nb_philos)
	{
		pthread_create(&data.philos[i].thread, NULL, routine, &data.philos[i]);
		i++;
	}
	i = 0;
	pthread_create(&monitor, NULL, monitor_routine, &data);
	while (i < data.nb_philos)
	{
		pthread_join(data.philos[i].thread, NULL);
		i++;
	}
	pthread_join(monitor, NULL);
	free_all(&data);
	return (0);
}
