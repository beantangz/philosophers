/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   philo_bonus.h                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mleineku <mleineku@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/05 18:38:45 by mleineku          #+#    #+#             */
/*   Updated: 2025/07/07 18:00:24 by mleineku         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PHILO_BONUS_H
# define PHILO_BONUS_H

# include <stdio.h>
# include <stdlib.h>
# include <unistd.h>
# include <fcntl.h>
# include <sys/types.h>
# include <sys/wait.h>
# include <sys/time.h>
# include <semaphore.h>
# include <signal.h>
# include <pthread.h> 

typedef struct s_rules
{
	int			nb_philo;
	int			time_die;
	int			time_eat;
	int			time_sleep;
	int			nb_must_eat;
	pid_t		*pids;
	sem_t		*forks;
	sem_t		*writing;
	sem_t		*dead;
	sem_t		*meal_check;
	long long	start_time;
}	t_rules;

typedef struct s_philo
{
	int			id;
	int			meals_eaten;
	long long	last_meal;
	t_rules		*rules;
}	t_philo;

int			ft_atoi(const char *nptr);
long long	timestamp(void);
long long	pcss_time(long long start_time);
void		print_action(t_philo *philo, char *str);
void		init_all(t_rules *rules, int argc, char **argv);
void		start_simulation(t_rules *rules);
void		*death_monitor(void *void_philo);
void		routine(t_philo *philo);
void		*death_monitor(void *arg);
void		clean_all(t_rules *rules, int is_parent);
#endif