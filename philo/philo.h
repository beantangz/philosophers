/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   philo.h                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mleineku <mleineku@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/30 17:49:23 by mleineku          #+#    #+#             */
/*   Updated: 2025/07/04 03:43:03 by mleineku         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PHILO_H
# define PHILO_H

# include <pthread.h>
# include <stdio.h>
# include <stdlib.h>
# include <unistd.h>
# include <sys/time.h>

typedef struct s_data	t_data;

typedef struct s_philo
{
	int				id;
	int				meals_eaten;
	long long		last_meal;
	pthread_t		thread;
	pthread_mutex_t	meal_lock;
	pthread_mutex_t	*left_fork;
	pthread_mutex_t	*right_fork;
	t_data			*data;
}t_philo;

struct s_data
{
	int				nb_philos;
	long long		time_to_die;
	long long		time_to_eat;
	long long		time_to_sleep;
	int				nb_must_eat;
	int				philo_full_count;
	int				someone_died;
	long long		start_time;
	pthread_mutex_t	meal_tchek;
	pthread_mutex_t	*forks;
	pthread_mutex_t	print_lock;
	pthread_mutex_t	death_lock;
	t_philo			*philos;
};

int			init_all(t_data *data, int ac, char **av);
int			ft_atoi(const char *nptr);
long long	timestamp(void);
void		print_action(t_philo *philo, char *msg);
void		use_time(long long time, t_data *data);
void		*routine(void *arg);
void		*monitor_routine(void *args);
void		death(t_data *data, int i);
long long	actualise_meal(t_data *data, int i);
int			tchek_full_count(t_data *data);
void		free_all(t_data *data);
long long	timmme(long long start_time);
void		print_dead(t_philo *philo, char *msg);

#endif