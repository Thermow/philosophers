/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   eat_n_sleep.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tchevall <tchevall@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/21 15:12:29 by tchevall          #+#    #+#             */
/*   Updated: 2025/10/17 13:24:12 by tchevall         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

static void	take_fork(t_philo *philo)
{
	if (!(philo->nb % 2))
	{
		pthread_mutex_lock(&philo->fork);
		print_action(philo, "has taken a fork");
		pthread_mutex_lock(&philo->right_philo->fork);
		print_action(philo, "has taken a fork");
	}
	else
	{
		pthread_mutex_lock(&philo->right_philo->fork);
		print_action(philo, "has taken a fork");
		pthread_mutex_lock(&philo->fork);
		print_action(philo, "has taken a fork");
	}
}

static void	unlock_fork(t_philo *philo)
{
	if (!(philo->nb % 2))
	{
		pthread_mutex_unlock(&philo->right_philo->fork);
		pthread_mutex_unlock(&philo->fork);
	}
	else
	{
		pthread_mutex_unlock(&philo->fork);
		pthread_mutex_unlock(&philo->right_philo->fork);
	}
}

void	eat(t_philo *philo)
{
	take_fork(philo);
	pthread_mutex_lock(&philo->data->use);
	philo->last_meal = get_time();
	pthread_mutex_unlock(&philo->data->use);
	print_action(philo, "is eating");
	ft_usleep(philo->data->time_to_eat, philo);
	pthread_mutex_lock(&philo->data->use);
	philo->meals++;
	if (philo->meals == philo->data->nb_of_meal)
		philo->data->all_eat++;
	pthread_mutex_unlock(&philo->data->use);
	unlock_fork(philo);
}

int	init_thread(t_philo *philo)
{
	int	i;

	i = -1;
	while (++i < philo->data->nb_philo)
		if (pthread_create(&philo[i].p_id, NULL, routine, &philo[i]))
			return (0);
	return (1);
}

int	wait_thread(t_philo *philo)
{
	int	i;

	i = -1;
	while (++i < philo->data->nb_philo)
		if (pthread_join(philo[i].p_id, NULL))
			return (0);
	return (1);
}
