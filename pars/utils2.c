/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils2.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: zyahansa <zyahansa@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/26 20:26:14 by zyahansa          #+#    #+#             */
/*   Updated: 2025/07/28 13:49:06 by zyahansa         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

void	free_mutex(t_philo_info *info, int flag)
{
	if (flag == 1)
		pthread_mutex_destroy(&info->die_lock);
	else if (flag == 2)
	{
		pthread_mutex_destroy(&info->die_lock);
		pthread_mutex_destroy(&info->write_lock);
	}
	else if (flag == 3)
	{
		pthread_mutex_destroy(&info->die_lock);
		pthread_mutex_destroy(&info->write_lock);
		pthread_mutex_destroy(&info->meal_lock);
	}
	free(info->fork);
	free(info->philos);
}

int	check_die(t_philo_info *info, int index, int *all_eat)
{
	int	exit;

	exit = 0;
	pthread_mutex_lock(&info->meal_lock);
	if (info->philos[index].meals_eaten < info->must_eat
		&& info->must_eat != -1)
		*all_eat = 0;
	if (get_time() - info->philos[index].last_meal > info->time_to_die)
	{
		someone_die(info, index);
		exit = 1;
	}
	pthread_mutex_unlock(&info->meal_lock);
	return (exit);
}

void	sleep_thinks(t_philo *philo)
{
	ft_sleep(philo->info->time_to_eat, philo->info);
	put_forks(philo);
	print_status("is sleeping", philo);
	ft_sleep(philo->info->time_to_sleep, philo->info);
	print_status("is thinking", philo);
}
