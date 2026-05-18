/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   routine.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tchevall <tchevall@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/20 17:22:20 by tchevall          #+#    #+#             */
/*   Updated: 2025/10/17 13:24:12 by tchevall         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

int	ft_usleep(size_t milliseconds, t_philo *philo)
{
	size_t	start;
	size_t	now;
	size_t	diff;

	start = get_time();
	now = start;
	while (now - start < milliseconds)
	{
		diff = milliseconds - (now - start);
		if (diff > 5)
			usleep(500);
		else
			usleep(100);
		now = get_time();
		pthread_mutex_lock(&philo->data->use);
		if (philo->data->dead)
			return (pthread_mutex_unlock(&philo->data->use), 0);
		pthread_mutex_unlock(&philo->data->use);
	}
	return (1);
}

static void	sleeping(t_philo *philo)
{
	print_action(philo, "is sleeping");
	ft_usleep(philo->data->time_to_sleep, philo);
}

static void	think(t_philo *philo)
{
	print_action(philo, "is thinking");
}

static void	wait_for_all(t_philo *philo)
{
	while (1)
	{
		pthread_mutex_lock(&philo->data->rdy);
		if (philo->data->start)
		{
			pthread_mutex_unlock(&philo->data->rdy);
			break ;
		}
		pthread_mutex_unlock(&philo->data->rdy);
		usleep(1000);
	}
}

void	*routine(void *arg)
{
	t_philo	*philo;

	philo = (t_philo *)arg;
	wait_for_all(philo);
	if (!(philo->nb % 2))
		ft_usleep(6, philo);
	if (philo->data->nb_philo == 1)
	{
		print_action(philo, "has taken a fork");
		return (NULL);
	}
	pthread_mutex_lock(&philo->data->use);
	while (!philo->data->dead)
	{
		pthread_mutex_unlock(&philo->data->use);
		eat(philo);
		sleeping(philo);
		think(philo);
		if (philo->data->nb_philo % 2 && \
		philo->data->time_to_eat >= philo->data->time_to_sleep)
			if (!ft_usleep(philo->data->time_to_eat, philo))
				return (NULL);
		pthread_mutex_lock(&philo->data->use);
	}
	return (pthread_mutex_unlock(&philo->data->use), NULL);
}
