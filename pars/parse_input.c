/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse_input.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: zyahansa <zyahansa@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/06 22:29:57 by zyahansa          #+#    #+#             */
/*   Updated: 2025/07/27 11:36:46 by zyahansa         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */


#include "philo.h"

void ft_sleep(long time_to, t_philo_info *info)
{
    long i;

    i = get_time();
    while (alive(info) && get_time() - i < time_to)
        usleep(100);
}

void ft_free(t_philo_info *info)
{
    int index;

    index = -1;
    pthread_mutex_destroy(&info->write_lock);
    pthread_mutex_destroy(&info->meal_lock);
    pthread_mutex_destroy(&info->die_lock);
    if (info->philos)
        free(info->philos);
    if (info->fork)
    {   
        while (++index < info->philo_number)
        {
            pthread_mutex_destroy(&info->fork[index]);
        }
        free(info->fork);
    }
}

int alive(t_philo_info *info)
{
    int alive;

    pthread_mutex_lock(&info->die_lock);
    alive = !info->someone_die;
    pthread_mutex_unlock(&info->die_lock);
    return (alive);
}

int	is_numeric(const char *str)
{
	int	i = 0;

	if (!str || !str[0])
		return (0);
	while (str[i] == ' ' || str[i] == '\t')
		i++;
	if (str[i] == '+')
		i++;
	if (!str[i])
		return (0);
	while (str[i])
	{
		if (str[i] < '0' || str[i] > '9')
			return (0);
		i++;
	}
	return (1);
}

int pars_input(int ac, char **av, t_philo_info *philo_gen_info)
{
    int i;

    i = 0;
    if (ac != 5 && ac != 6)
        return (1);
    while (++i < ac)
    {    
        if (!is_numeric(av[i]) || ft_atoi(av[i]) <= 0)
            return 1;
    }
    philo_gen_info->philo_number = ft_atoi(av[1]);
    philo_gen_info->time_to_die = ft_atoi(av[2]);
    philo_gen_info->time_to_eat = ft_atoi(av[3]);
    philo_gen_info->time_to_sleep = ft_atoi(av[4]);
    if (ac == 6)
        philo_gen_info->must_eat = ft_atoi(av[5]);
    else
        philo_gen_info->must_eat = -1;
    return 0;
}