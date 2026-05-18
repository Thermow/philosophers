/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   philo_utils.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tchevall <tchevall@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/18 15:24:08 by tchevall          #+#    #+#             */
/*   Updated: 2025/10/17 13:24:12 by tchevall         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

long long	get_time(void)
{
	long long			ms;
	struct timeval		tv;

	gettimeofday(&tv, 0);
	ms = (tv.tv_sec * 1000) + (tv.tv_usec / 1000);
	return (ms);
}

int	ft_atoi(const char *nptr)
{
	int		res;
	int		sign;
	char	*num;

	num = (char *)nptr;
	sign = 1;
	while ((*num >= 9 && *num <= 13) || *num == 32)
		num++;
	if (*num == '+' || *num == '-')
	{
		if (*num == '-')
			sign = -sign;
		num++;
		if (*num == '+' || *num == '-')
			return (0);
	}
	res = 0;
	while (*num >= '0' && *num <= '9')
	{
		res = res * 10 + *num - 48;
		num++;
	}
	return (res * sign);
}

int	is_valid(const char *str)
{
	int			i;
	int			sign;
	long long	n;

	sign = 1;
	i = 0;
	while ((str[i] >= 9 && str[i] <= 13) || str[i] == 32)
		i++;
	if (str[i] == '-' || str[i] == '+')
		if (str[i++] == '-')
			sign = -sign;
	if (str[i] == '-' || str[i] == '+')
		return (0);
	if (str[i] < '0' || str[i] > '9')
		return (0);
	n = 0;
	while (str[i] >= '0' && str[i] <= '9')
	{
		n = n * 10 + (str[i++] - '0');
		if ((sign * n) > 2147483647 || (sign * n) <= 0)
			return (0);
	}
	if (str[i] != 0)
		return (2);
	return (1);
}

int	print_action(t_philo *philo, char *msg)
{
	suseconds_t	timestamp;

	timestamp = get_time() - philo->data->time;
	pthread_mutex_lock(&philo->data->print);
	pthread_mutex_lock(&philo->data->use);
	if (philo->data->dead)
	{
		pthread_mutex_unlock(&philo->data->print);
		pthread_mutex_unlock(&philo->data->use);
		return (0);
	}
	printf("%lu %d %s\n", timestamp, philo->nb + 1, msg);
	pthread_mutex_unlock(&philo->data->print);
	pthread_mutex_unlock(&philo->data->use);
	return (1);
}

void	ft_putstr_fd(char *s, int fd)
{
	while (s && *s)
		write(fd, s++, 1);
}
