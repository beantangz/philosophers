/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils2.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mleineku <mleineku@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/02 14:37:23 by mleineku          #+#    #+#             */
/*   Updated: 2025/07/04 03:45:34 by mleineku         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

void	death(t_data *data, int i)
{
	pthread_mutex_lock(&data->death_lock);
	data->someone_died = 1;
	pthread_mutex_unlock(&data->death_lock);
	printf("%lld %d %s\n", timmme(data->start_time), data->philos[i].id, "died");
}

long long	actualise_meal(t_data *data, int i)
{
	long long	value;

	value = 0;
	pthread_mutex_lock(&data->philos[i].meal_lock);
	value = timmme(data->start_time) - data->philos[i].last_meal;
	pthread_mutex_unlock(&data->philos[i].meal_lock);
	return (value);
}

int	tchek_full_count(t_data *data)
{
	pthread_mutex_lock(&data->meal_tchek);
	if (data->philo_full_count == data->nb_philos)
	{
		pthread_mutex_lock(&data->death_lock);
		data->someone_died = 1;
		pthread_mutex_unlock(&data->death_lock);
		pthread_mutex_unlock(&data->meal_tchek);
		return (1);
	}
	pthread_mutex_unlock(&data->meal_tchek);
	return (0);
}

void	free_all(t_data *data)
{
	int	i;

	i = 0;
	while (i < data->nb_philos)
	{
		pthread_mutex_destroy(&data->forks[i]);
		i++;
	}
	free(data->forks);
	pthread_mutex_destroy(&data->print_lock);
	pthread_mutex_destroy(&data->death_lock);
	pthread_mutex_destroy(&data->meal_tchek);
	free(data->philos);
}

void	use_time(long long time, t_data *data)
{
	long long	start;

	start = timmme(data->start_time);
	while (timmme(data->start_time) - start < time)
	{
		pthread_mutex_lock(&data->death_lock);
		if (data->someone_died)
		{
			pthread_mutex_unlock(&data->death_lock);
			break ;
		}
		pthread_mutex_unlock(&data->death_lock);
		usleep(500);
	}
}
