/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   philo.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tchevall <tchevall@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/17 13:23:43 by tchevall          #+#    #+#             */
/*   Updated: 2025/10/17 13:23:53 by tchevall         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

static int	ate_enough(t_data *check)
{
	pthread_mutex_lock(&check->use);
	if (check->all_eat == check->nb_philo)
		return (check->dead = 1, pthread_mutex_unlock(&check->use), 1);
	return (pthread_mutex_unlock(&check->use), 0);
}

static int	check_dead(t_philo *philo)
{
	int	time_since_last_meal;

	pthread_mutex_lock(&philo->data->use);
	if (philo->data->dead)
		return (pthread_mutex_unlock(&philo->data->use), 1);
	time_since_last_meal = (get_time() - philo->last_meal);
	pthread_mutex_unlock(&philo->data->use);
	if (time_since_last_meal >= philo->data->time_to_die)
	{
		print_action(philo, "died");
		pthread_mutex_lock(&philo->data->use);
		philo->data->dead = 1;
		pthread_mutex_unlock(&philo->data->use);
		return (1);
	}
	return (0);
}

static void	*check_guys(t_data *check)
{
	int	i;

	while (1)
	{
		if (check->nb_of_meal != -42)
			if (ate_enough(check))
				return (NULL);
		i = -1;
		while (++i < check->nb_philo)
			if (check_dead(&check->philo[i]))
				return (NULL);
		usleep(1000);
	}
	return (NULL);
}

void	get_ready(t_philo *philo)
{
	int			i;
	suseconds_t	time;

	i = -1;
	time = get_time();
	pthread_mutex_lock(&philo->data->rdy);
	while (++i < philo->data->nb_philo)
		philo[i].last_meal = get_time();
	philo->data->start = 1;
	philo->data->time = time;
	pthread_mutex_unlock(&philo->data->rdy);
}

int	main(int argc, char **argv)
{
	t_philo		*philo;
	t_data		data;

	if (argc < 5 || argc > 6)
		return (ft_putstr_fd("Error, wrong usage", 2), 1);
	if (!init_data(&data, argv, argc))
	{
		ft_putstr_fd("Error, over / underflow || negativ or null value", 2);
		return (1);
	}
	philo = init_philo(&data);
	if (!philo)
		return (0);
	if (!init_thread(philo))
		return (wait_thread(philo), clear_all(philo, data), 1);
	get_ready(philo);
	return (check_guys(&data), wait_thread(philo), free(philo), 0);
}
