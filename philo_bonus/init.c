/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mleineku <mleineku@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/05 18:40:07 by mleineku          #+#    #+#             */
/*   Updated: 2025/07/07 17:48:49 by mleineku         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo_bonus.h"

void	init_all(t_rules *rules, int ac, char **av)
{
	rules->nb_philo = ft_atoi(av[1]);
	rules->time_die = ft_atoi(av[2]);
	rules->time_eat = ft_atoi(av[3]);
	rules->time_sleep = ft_atoi(av[4]);
	rules->nb_must_eat = -1;
	if (ac == 6)
		rules->nb_must_eat = ft_atoi(av[5]);
	rules->pids = malloc(sizeof(pid_t) * rules->nb_philo);
	sem_unlink("/forks");
	sem_unlink("/writing");
	sem_unlink("/meal_check");
	rules->forks = sem_open("/forks", O_CREAT, 0644, rules->nb_philo);
	rules->writing = sem_open("/writing", O_CREAT, 0644, 1);
	rules->meal_check = sem_open("/meal_check", O_CREAT, 0644, 1);
	rules->start_time = timestamp();
}
