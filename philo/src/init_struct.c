/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init_struct.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tchevall <tchevall@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/21 15:08:10 by tchevall          #+#    #+#             */
/*   Updated: 2025/10/17 13:24:12 by tchevall         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

static void	init_mutex(t_data *data)
{
	pthread_mutex_init(&data->print, NULL);
	pthread_mutex_init(&data->rdy, NULL);
	pthread_mutex_init(&data->use, NULL);
}

int	init_data(t_data *data, char **argv, int argc)
{
	int	i;

	i = 1;
	while (argv[i])
		if (!is_valid(argv[i++]))
			return (0);
	data->nb_philo = ft_atoi(argv[1]);
	data->time_to_die = ft_atoi(argv[2]);
	data->time_to_eat = ft_atoi(argv[3]);
	data->time_to_sleep = ft_atoi(argv[4]);
	data->start = 0;
	data->time = 0;
	data->dead = 0;
	data->all_eat = 0;
	init_mutex(data);
	if (argc == 6)
		data->nb_of_meal = ft_atoi(argv[5]);
	else
		data->nb_of_meal = -42;
	return (1);
}

t_philo	*init_philo(t_data *data)
{
	t_philo	*philo;
	int		i;

	i = -1;
	philo = malloc(sizeof(t_philo) * data->nb_philo);
	if (!philo)
		return (0);
	while (++i < data->nb_philo)
	{
		pthread_mutex_init(&philo[i].fork, NULL);
		philo[i].data = data;
		philo[i].nb = i;
		philo[i].last_meal = 0;
		philo[i].p_id = 0;
		if (data->nb_philo == 1)
			philo[i].right_philo = NULL;
		if (i < data->nb_philo - 1)
			philo[i].right_philo = &philo[i + 1];
		else
			philo[i].right_philo = &philo[0];
		philo[i].meals = 0;
	}
	data->philo = philo;
	return (philo);
}

void	clear_all(t_philo *philo, t_data data)
{
	int	i;

	i = -1;
	while (++i < philo->data->nb_philo)
		pthread_mutex_destroy(&philo[i].fork);
	pthread_mutex_destroy(&data.print);
	pthread_mutex_destroy(&data.rdy);
	pthread_mutex_destroy(&data.use);
	free(philo);
}
