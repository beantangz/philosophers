/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mleineku <mleineku@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/05 18:43:24 by mleineku          #+#    #+#             */
/*   Updated: 2025/07/07 18:00:09 by mleineku         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo_bonus.h"

int	main(int ac, char **av)
{
	t_rules	rules;

	if (ac != 5 && ac != 6)
	{
		printf("Error: wrong arguments\n");
		return (1);
	}
	if (ft_atoi(av[1]) <= 0)
	{
		printf("error : need  nb_philo > 0\n");
		return (1);
	}
	if (ft_atoi(av[1]) == 1)
	{
		printf("0 1 died\n");
		exit (1);
	}
	init_all(&rules, ac, av);
	start_simulation(&rules);
	clean_all(&rules, 1);
	return (0);
}
