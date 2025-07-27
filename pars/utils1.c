/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils1.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: zyahansa <zyahansa@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/23 14:58:39 by zyahansa          #+#    #+#             */
/*   Updated: 2025/07/27 10:06:48 by zyahansa         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */


#include "philo.h"

void all_ate(t_philo_info *info)
{
                pthread_mutex_lock(&info->die_lock);
            info->someone_die = 1;
            pthread_mutex_unlock(&info->die_lock);
}

void someone_die(t_philo_info *info, int index)
{
    pthread_mutex_unlock(&info->meal_lock);
    pthread_mutex_lock(&info->die_lock);
                info->someone_die = 1;
    pthread_mutex_unlock(&info->die_lock);
    pthread_mutex_lock(&info->write_lock);
    printf("%ld %d died\n", get_time() - info->start_time, info->philos[index].philo_id);
    pthread_mutex_unlock(&info->write_lock);
}

void print_status(char *string, t_philo *philo)
{
    long time;

    pthread_mutex_lock(&philo->info->write_lock);
    if (alive(philo->info))
    {
        time = get_time() - philo->info->start_time;
        printf("%ld %d %s\n", time, philo->philo_id, string);
    }
    pthread_mutex_unlock(&philo->info->write_lock);    
}

long get_time()
{
    struct timeval time;
    gettimeofday(&time, NULL);
    return (time.tv_sec * 1000) + (time.tv_usec / 1000);
}

void *one_philo_case(t_philo *philo)
{
        pthread_mutex_lock(philo->left_fork);
        print_status("has taken a fork", philo);
        ft_sleep(philo->info->time_to_die + 1, philo->info);
        pthread_mutex_unlock(philo->left_fork);
        return (NULL);
}