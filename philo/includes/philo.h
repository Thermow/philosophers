/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   philo.h                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tchevall <tchevall@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/17 15:38:25 by tchevall          #+#    #+#             */
/*   Updated: 2025/10/17 15:38:44 by tchevall         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PHILO_H
# define PHILO_H

# include <unistd.h>
# include <pthread.h>
# include <stdio.h>
# include <sys/time.h>
# include <stdlib.h>

typedef struct s_philo	t_philo;

typedef struct s_data{
	suseconds_t		time;
	int				all_eat;
	long long		nb_philo;
	long long		nb_of_meal;
	long long		time_to_die;
	long long		time_to_eat;
	long long		time_to_sleep;
	long long		start;
	int				dead;
	pthread_mutex_t	rdy;
	pthread_mutex_t	use;
	pthread_mutex_t	print;
	struct s_philo	*philo;
}t_data;

typedef struct s_philo{
	long long		meals;
	long long		last_meal;
	int				nb;
	pthread_mutex_t	fork;
	pthread_t		p_id;
	t_data			*data;
	t_philo			*right_philo;
}	t_philo;

// Parse and utils
int			is_valid(const char *str);
int			ft_atoi(const char *nptr);
void		ft_putstr_fd(char *s, int fd);
long long	get_time(void);

// Init structs
int			init_data(t_data *data, char **argv, int argc);
t_philo		*init_philo(t_data *data);

//Routine n Threads
int			init_thread(t_philo *philo);
int			wait_thread(t_philo *philo);
void		clear_all(t_philo *philo, t_data data);
void		eat(t_philo *philo);
void		*routine(void *arg);
int			print_action(t_philo *philo, char *msg);
int			ft_usleep(size_t milliseconds, t_philo *philo);
#endif