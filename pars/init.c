/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: zyahansa <zyahansa@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/06 22:31:20 by zyahansa          #+#    #+#             */
/*   Updated: 2025/07/27 10:10:01 by zyahansa         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"


void *thread_safety(void *arg)
{
    t_philo_info *info = (t_philo_info *)arg;
    int index;
    int all_eat;

    while (alive(info)) 
    {
        (1) && (index = -1, all_eat = 1);
        all_eat = 1;
        while (++index < info->philo_number)
        {
            pthread_mutex_lock(&info->meal_lock);
            if (get_time() - info->philos[index].last_meal > info->time_to_die)
            {
                someone_die(info, index);
                return (NULL);
            }
            if (info->philos[index].meals_eaten < info->must_eat && info->must_eat != -1)
                all_eat = 0;
            pthread_mutex_unlock(&info->meal_lock);
        }
        if (all_eat && info->must_eat != -1)
        {
            all_ate(info);
            return (NULL);
        }
    }
    return (NULL);
}

void put_forks(t_philo *philo)
{
    pthread_mutex_unlock(philo->right_fork);
    pthread_mutex_unlock(philo->left_fork);
}

void take_forks(t_philo *philo)
{
    if (alive(philo->info))
    {   
        if (philo->info->philo_number % 2 == 1)
        {
            pthread_mutex_lock(philo->left_fork);   
            print_status("has taking a fork", philo);
            pthread_mutex_lock(philo->right_fork);
            print_status("has taking a fork", philo);
        }
        else
        {
            pthread_mutex_lock(philo->right_fork);
            print_status("has taking a fork", philo);
            pthread_mutex_lock(philo->left_fork);
            print_status("has taking a fork", philo);
        }
    }
}

void *philo_routine(void *arg)
{
    t_philo *philo = (t_philo *)arg;
    if (philo->info->philo_number == 1)
        return (one_philo_case(philo));
    if (philo->philo_id % 2 == 0)
        usleep(philo->info->time_to_eat * 1000);
    while(alive(philo->info))
    {
        take_forks(philo);
        if (!alive(philo->info))
        {
            put_forks(philo);
            break;
        }
        print_status("is eating", philo);
        pthread_mutex_lock(&philo->info->meal_lock);
        philo->last_meal = get_time();
        philo->meals_eaten++;
        pthread_mutex_unlock(&philo->info->meal_lock);
        ft_sleep(philo->info->time_to_eat, philo->info);
        put_forks(philo);
        if (!alive(philo->info))
            break;
        print_status("is sleeping", philo);
        if(!alive(philo->info))
            break;
        ft_sleep(philo->info->time_to_sleep, philo->info);
        print_status("is thinking", philo);
    }
    return (NULL);
}

int pthread_creation(t_philo_info *info)
{    
    int index;

    index = -1;
    info->start_time = get_time();
    while (++index < info->philo_number)
        info->philos[index].last_meal = info->start_time;
    index = -1;
    while (++index < info->philo_number)
    {
        if (pthread_create(&info->philos[index].thread, NULL, philo_routine, &info->philos[index]))
        {
            write(2, "Error create thread\n", 20);
            return (1);
        }
    }
    if (pthread_create(&info->thread_safety, NULL, thread_safety, info))
        return (1);   
    return (0);
}
