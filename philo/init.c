/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mleineku <mleineku@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/30 17:52:44 by mleineku          #+#    #+#             */
/*   Updated: 2025/07/06 23:31:20 by mleineku         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

void	assign_fork(t_data *data, int i)
{
	data->philos[i].left_fork = &data->forks[i];
	data->philos[i].right_fork = &data->forks[(i + 1) % data->nb_philos];
}

void	init_philos_mutex_fork(t_data *data)
{
	int	i;

	i = 0;
	data->forks = malloc(sizeof(pthread_mutex_t) * data->nb_philos);
	if (!data)
		return ;
	pthread_mutex_init(&data->print_lock, NULL);
	pthread_mutex_init(&data->death_lock, NULL);
	pthread_mutex_init(&data->meal_tchek, NULL);
	while (i < data -> nb_philos)
	{
		pthread_mutex_init(&data->forks[i], NULL);
		i++;
	}
	i = 0;
	while (i < data -> nb_philos)
	{
		data->philos[i].id = i + 1;
		data->philos[i].meals_eaten = 0;
		data->philos[i].last_meal = timestamp();
		data->philos[i].data = data;
		pthread_mutex_init(&data->philos[i].meal_lock, NULL);
		assign_fork(data, i);
		i++;
	}
}

int	tchek_philo_nbr(char **av)
{
	if (ft_atoi(av[1]) == 1)
	{
		printf("0 1 died\n");
		return (1);
	}
	if (ft_atoi(av[1]) <= 0)
	{
		printf("error : need nb_philos > 0\n");
		return (1);
	}
	return (0);
}

int	init_all(t_data *data, int ac, char **av)
{
	int	i;

	i = 0;
	if (ac == 5 || ac == 6)
	{
		if (tchek_philo_nbr(av) != 0)
			return (1);
		data -> nb_philos = ft_atoi(av[1]);
		data -> time_to_die = ft_atoi(av[2]);
		data -> time_to_eat = ft_atoi(av[3]);
		data -> time_to_sleep = ft_atoi(av[4]);
		data -> someone_died = 0;
		data -> start_time = timestamp();
		data -> philos = malloc(sizeof(t_philo) * ft_atoi(av[1]));
		data -> philo_full_count = 0;
		if (!data->philos)
			return (1);
		data -> nb_must_eat = -1;
		if (ac == 6)
			data -> nb_must_eat = ft_atoi(av[5]);
		init_philos_mutex_fork(data);
		return (0);
	}
	printf("wrong argument number");
	return (1);
}

void	print_dead(t_philo *philo, char *msg)
{
	printf("%lld %d %s\n", timmme(philo->data->start_time), philo->id, msg);
}
