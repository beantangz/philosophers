/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   routine.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mleineku <mleineku@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/05 19:27:50 by mleineku          #+#    #+#             */
/*   Updated: 2025/07/07 18:05:08 by mleineku         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo_bonus.h"

void	start_simulation(t_rules *rules)
{
	int		i;
	t_philo	philo;

	i = 0;
	while (i < rules->nb_philo)
	{
		rules->pids[i] = fork();
		if (rules->pids[i] == 0)
		{
			philo.id = i + 1;
			philo.rules = rules;
			philo.meals_eaten = 0;
			philo.last_meal = pcss_time(rules->start_time);
			routine(&philo);
			exit (0);
		}
		i++;
	}
	waitpid(-1, NULL, 0);
	i = 0;
	while (i < rules->nb_philo)
		kill(rules->pids[i++], SIGKILL);
}

void	routine(t_philo *philo)
{
	pthread_t	monitor;

	pthread_create(&monitor, NULL, death_monitor, philo);
	pthread_detach(monitor);
	while (1)
	{
		sem_wait(philo->rules->forks);
		print_action(philo, "has taken a fork");
		sem_wait(philo->rules->forks);
		print_action(philo, "has taken a fork");
		print_action(philo, "is eating");
		philo->last_meal = pcss_time(philo->rules->start_time);
		usleep(philo->rules->time_eat * 1000);
		sem_post(philo->rules->forks);
		sem_post(philo->rules->forks);
		print_action(philo, "is sleeping");
		usleep(philo->rules->time_sleep * 1000);
		print_action(philo, "is thinking");
		if (philo->rules->nb_must_eat > -1
			&& ++philo->meals_eaten >= philo->rules->nb_must_eat)
		{
			clean_all(philo->rules, 0);
			exit(0);
		}
	}
}

void	*death_monitor(void *arg)
{
	t_philo	*philo;

	philo = (t_philo *)arg;
	while (1)
	{
		sem_wait(philo->rules->meal_check);
		if (pcss_time(philo->rules->start_time) - philo->last_meal
			> philo->rules->time_die)
		{
			sem_post(philo->rules->meal_check);
			print_action(philo, "died");
			clean_all(philo->rules, 0);
			exit(1);
		}
		sem_post(philo->rules->meal_check);
		usleep(1000);
	}
	return (NULL);
}
