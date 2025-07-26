/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: zyahansa <zyahansa@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/06 22:31:20 by zyahansa          #+#    #+#             */
/*   Updated: 2025/07/26 15:55:48 by zyahansa         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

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


void print_status(char *string, t_philo *philo)
{
    long time;

    time = get_time() - philo->info->start_time;
    pthread_mutex_lock(&philo->info->write_lock);
    if (!philo->info->someone_die)
        printf("%ld %d %s\n", time, philo->philo_id, string);
    pthread_mutex_unlock(&philo->info->write_lock);    
}

void ft_sleep(long time_to, t_philo_info *info)
{
    long i;

    i = get_time();
    while (alive(info) && get_time() - i < time_to)
        usleep(100);
}

long get_time()
{
    struct timeval time;
    gettimeofday(&time, NULL);
    return (time.tv_sec * 1000) + (time.tv_usec / 1000);
}

void *thread_safety(void *arg)
{
    t_philo_info *info = (t_philo_info *)arg;
    int index;
    int all_eat;

    while (alive(info)) 
    {
        index = -1;
        all_eat = 1;
        while (++index < info->philo_number)
        {
            pthread_mutex_lock(&info->meal_lock);
            if (get_time() - info->philos[index].last_meal > info->time_to_die)
            {
                pthread_mutex_unlock(&info->meal_lock);
                pthread_mutex_lock(&info->write_lock);
                printf("%ld %d died\n", get_time() - info->start_time, info->philos[index].philo_id);
                pthread_mutex_unlock(&info->write_lock);
                pthread_mutex_lock(&info->die_lock);
                info->someone_die = 1;
                pthread_mutex_unlock(&info->die_lock);
                return (NULL);
            }
            if (info->philos[index].meals_eaten < info->must_eat && info->must_eat != -1)
                all_eat = 0;
            pthread_mutex_unlock(&info->meal_lock);
        }
        if (all_eat && info->must_eat != -1)
        {
            pthread_mutex_lock(&info->die_lock);
            info->someone_die = 1;
            pthread_mutex_unlock(&info->die_lock);
            return (NULL);
        }
        usleep(100);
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
    // if (philo->info->philo_number % 2 == 0)
    // {
        pthread_mutex_lock(philo->left_fork);   
        print_status("has taking a fork", philo);
        pthread_mutex_lock(philo->right_fork);
        print_status("has taking a fork", philo);
    // }
    // else
    // {
    //     pthread_mutex_lock(philo->right_fork);
    //     print_status("has taking a fork", philo);
    //     pthread_mutex_lock(philo->left_fork);
    //     print_status("has taking a fork", philo);
    // }
}

void *philo_routine(void *arg)
{
    t_philo *philo = (t_philo *)arg;
    if (philo->info->philo_number % 2 == 0)
        usleep(philo->info->time_to_eat);
    // while(alive(philo->info))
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
        print_status("is sleeping", philo);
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
