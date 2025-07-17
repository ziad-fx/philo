/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: zyahansa <zyahansa@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/06 22:31:20 by zyahansa          #+#    #+#             */
/*   Updated: 2025/07/10 18:04:41 by zyahansa         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"


int philo_routine()
{

}

int init_fork_philo(t_philo_info *info)
{
    int index;
    int next;

    index = -1;
    info->fork = malloc(sizeof(pthread_mutex_t) * (info->philo_number));
    if (!info->fork)
        return (1);
    while (++index < info->philo_number)
    {
        if(pthread_mutex_init(&info->fork[index], NULL))
            return (1);
    }
    if(pthread_mutex_init(&info->write_lock, NULL))
        return (1);//destroy forks
    if(pthread_mutex_init(&info->meal_lock, NULL))
    {
        pthread_mutex_init(&info->write_lock, NULL);
        return (1);
    }

    info->philos = malloc(sizeof(t_philo) * info->philo_number );
    if (!info->philos)
        return (1);
    index = -1;
    while (++index < info->philo_number)
    {
        info->philos[index].philo_id = index + 1;
        info->philos[index].meals_eaten = 0;
        info->philos[index].last_meal = 0;
        info->philos[index].left_fork = &info->fork[index];
        next = (index + 1) % info->philo_number;
        info->philos[index].right_fork = &info->fork[next];
        info->philos[index].info = info;
    } 
    info->someone_die = 0;
    info->start_time = 0;
    return (0);
}

int pthread_creation(t_philo_info *info)
{
    int index;

    index = -1;
    while (++index < info->philo_number)
    {
        if (pthread_create(&info->philos[index].thread, NULL, philo_routine, &info->philos[index] != 0))
        {
            write(2, "Error creat thread\n", 20);
            return (1);
        }
        usleep(100);
    }
}
//////////////////////////////////////////////////////////










int init_fork_philo(t_philo_info *info)
{
    int index;
    int next;

    index = -1;
    // 1. Initialize fork mutexes
    info->fork = malloc(sizeof(pthread_mutex_t) * info->philo_number);
    if (!info->fork)
        return (1);
    while (++index < info->philo_number)
    {
        if (pthread_mutex_init(&info->fork[index], NULL))
            return (free(info->fork), 1);
    }

    // 2. Initialize additional mutexes
    if (pthread_mutex_init(&info->write_lock, NULL))
        return (destroy_forks(info, index), 1);
    if (pthread_mutex_init(&info->meal_lock, NULL))
    {
        pthread_mutex_destroy(&info->write_lock);
        return (destroy_forks(info, info->philo_number), 1);
    }

    // 3. Initialize philosophers
    info->philos = malloc(sizeof(t_philo) * info->philo_number);
    if (!info->philos)
    {
        pthread_mutex_destroy(&info->write_lock);
        pthread_mutex_destroy(&info->meal_lock);
        return (destroy_forks(info, info->philo_number), 1);
    }

    // 4. Set up philosopher data
    index = -1;
    while (++index < info->philo_number)
    {
        info->philos[index].philo_id = index + 1;
        info->philos[index].meals_eaten = 0;
        info->philos[index].last_meal = 0; // Will be set when simulation starts
        info->philos[index].left_fork = &info->fork[index];
        next = (index + 1) % info->philo_number;
        info->philos[index].right_fork = &info->fork[next];
        info->philos[index].info = info;
    }
    
    // 5. Initialize simulation control variables
    info->someone_die = 0;
    info->start_time = 0; // Will be set when simulation starts
    
    return (0);
}

// Helper function to clean up forks if initialization fails
static int destroy_forks(t_philo_info *info, int count)
{
    int i;

    i = -1;
    while (++i < count)
        pthread_mutex_destroy(&info->fork[i]);
    free(info->fork);
    return (1);
}