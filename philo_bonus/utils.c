/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mleineku <mleineku@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/05 19:24:43 by mleineku          #+#    #+#             */
/*   Updated: 2025/07/07 18:06:25 by mleineku         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo_bonus.h"

long long	timestamp(void)
{
	struct timeval	tv;

	gettimeofday(&tv, NULL);
	return ((tv.tv_sec * 1000) + (tv.tv_usec / 1000));
}

long long	pcss_time(long long start_time)
{
	return (timestamp() - start_time);
}

void	print_action(t_philo *philo, char *str)
{
	sem_wait(philo->rules->writing);
	printf("%lld %d %s\n", pcss_time(philo->rules->start_time), philo->id, str);
	sem_post(philo->rules->writing);
}

void	clean_all(t_rules *rules, int is_parent)
{
	if (rules->forks)
	{
		sem_close(rules->forks);
		if (is_parent == 1)
			sem_unlink("/forks");
	}
	if (rules->writing)
	{
		sem_close(rules->writing);
		if (is_parent == 1)
			sem_unlink("/writing");
	}
	if (rules->meal_check)
	{
		sem_close(rules->meal_check);
		if (is_parent == 1)
			sem_unlink("/meal_check");
	}
	if (rules->pids)
		free(rules->pids);
}
