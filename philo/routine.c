/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   routine.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mleineku <mleineku@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/01 16:05:39 by mleineku          #+#    #+#             */
/*   Updated: 2025/07/05 19:30:31 by mleineku         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

void	eat(t_philo *philo)
{
	pthread_mutex_lock(philo->left_fork);
	print_action(philo, "has taken a fork");
	pthread_mutex_lock(philo->right_fork);
	print_action(philo, "has taken a fork");
	pthread_mutex_lock(&philo->meal_lock);
	philo->last_meal = timmme(philo->data->start_time);
	pthread_mutex_unlock(&philo->meal_lock);
	print_action(philo, "is eating");
	use_time(philo->data->time_to_eat, philo->data);
	philo->meals_eaten++;
	if (philo->data->nb_must_eat > 0
		&& philo->meals_eaten == philo->data->nb_must_eat)
	{
		pthread_mutex_lock(&philo->data->meal_tchek);
		philo->data->philo_full_count++;
		pthread_mutex_unlock(&philo->data->meal_tchek);
	}
	pthread_mutex_unlock(philo->left_fork);
	pthread_mutex_unlock(philo->right_fork);
}

void	*routine(void *arg)
{
	t_philo	*philo;

	philo = (t_philo *)arg;
	if (philo->id % 2 == 0)
		usleep(1000);
	while (1)
	{
		pthread_mutex_lock(&philo->data->death_lock);
		if (philo->data->someone_died)
		{
			pthread_mutex_unlock(&philo->data->death_lock);
			break ;
		}
		pthread_mutex_unlock(&philo->data->death_lock);
		eat(philo);
		print_action(philo, "is sleeping");
		use_time(philo->data->time_to_sleep, philo->data);
		print_action(philo, "is thinking");
	}
	return (NULL);
}

void	*monitor_routine(void *args)
{
	t_data		*data;
	long long	time_since_meal;
	int			i;

	data = (t_data *)args;
	while (1)
	{
		i = -1;
		while (++i < data->nb_philos)
		{
			time_since_meal = actualise_meal(data, i);
			if (time_since_meal > data->time_to_die)
			{
				death(data, i);
				return (NULL);
			}
		}
		if (data->nb_must_eat > 0)
		{
			if (tchek_full_count(data) == 1)
				return (NULL);
		}
		usleep(1000);
	}
	return (NULL);
}
