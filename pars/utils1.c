/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils1.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: zyahansa <zyahansa@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/23 14:58:39 by zyahansa          #+#    #+#             */
/*   Updated: 2025/07/26 15:52:01 by zyahansa         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

// philo.h
#ifndef PHILO_H
# define PHILO_H

# include <stdio.h>
# include <stdlib.h>
# include <unistd.h>
# include <pthread.h>
# include <sys/time.h>
# include <string.h>

typedef struct s_philo
{
    int             philo_id;
    int             meals_eaten;
    long            last_meal;
    pthread_mutex_t *left_fork;
    pthread_mutex_t *right_fork;
    pthread_t       thread;
    struct s_philo_info *info;
} t_philo;

typedef struct s_philo_info
{
    int             philo_number;
    long            time_to_die;
    long            time_to_eat;
    long            time_to_sleep;
    int             must_eat;
    int             someone_die;
    long            start_time;
    pthread_mutex_t *fork;
    pthread_mutex_t write_lock;
    pthread_mutex_t meal_lock;
    pthread_mutex_t die_lock;
    pthread_t       thread_safety;
    t_philo         *philos;
} t_philo_info;

// Function prototypes
int     pars_input(int ac, char **av, t_philo_info *philo);
int     ft_atoi(const char *str);
int     is_numeric(const char *str);
void    ft_free(t_philo_info *info);
int     alive(t_philo_info *info);
void    print_status(char *string, t_philo *philo);
void    ft_sleep(long time_to, t_philo_info *info);
long    get_time(void);
void    *thread_safety(void *arg);
void    put_forks(t_philo *philo);
void    take_forks(t_philo *philo);
void    *philo_routine(void *arg);
int     pthread_creation(t_philo_info *info);
int     join_pthread(t_philo_info *info);
int     init_fork_philo(t_philo_info *info);

#endif

//=============================================================================
// utils.c
//=============================================================================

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

    pthread_mutex_lock(&philo->info->write_lock);
    if (!philo->info->someone_die)
    {
        time = get_time() - philo->info->start_time;
        printf("%ld %d %s\n", time, philo->philo_id, string);
    }
    pthread_mutex_unlock(&philo->info->write_lock);    
}

void ft_sleep(long time_to, t_philo_info *info)
{
    long start_time;

    start_time = get_time();
    while (alive(info) && (get_time() - start_time) < time_to)
        usleep(500);
}

long get_time(void)
{
    struct timeval time;
    
    gettimeofday(&time, NULL);
    return (time.tv_sec * 1000) + (time.tv_usec / 1000);
}

//=============================================================================
// monitor.c
//=============================================================================

#include "philo.h"

void *thread_safety(void *arg)
{
    t_philo_info *info = (t_philo_info *)arg;
    int index;
    int all_ate_enough;

    while (alive(info)) 
    {
        index = -1;
        all_ate_enough = 1;
        
        // Check if any philosopher died
        while (++index < info->philo_number)
        {
            pthread_mutex_lock(&info->meal_lock);
            if (get_time() - info->philos[index].last_meal > info->time_to_die)
            {
                pthread_mutex_unlock(&info->meal_lock);
                pthread_mutex_lock(&info->die_lock);
                info->someone_die = 1;
                pthread_mutex_unlock(&info->die_lock);
                pthread_mutex_lock(&info->write_lock);
                printf("%ld %d died\n", get_time() - info->start_time, info->philos[index].philo_id);
                pthread_mutex_unlock(&info->write_lock);
                return (NULL);
            }
            // Check if this philosopher has eaten enough
            if (info->must_eat != -1 && info->philos[index].meals_eaten < info->must_eat)
                all_ate_enough = 0;
            pthread_mutex_unlock(&info->meal_lock);
        }
        
        // If all philosophers have eaten enough meals, stop simulation
        if (all_ate_enough && info->must_eat != -1)
        {
            pthread_mutex_lock(&info->die_lock);
            info->someone_die = 1;
            pthread_mutex_unlock(&info->die_lock);
            return (NULL);
        }
        usleep(1000);
    }
    return (NULL);
}

//=============================================================================
// philo_actions.c
//=============================================================================

#include "philo.h"

void put_forks(t_philo *philo)
{
    pthread_mutex_unlock(philo->right_fork);
    pthread_mutex_unlock(philo->left_fork);
}

void take_forks(t_philo *philo)
{
    // Special case: single philosopher
    if (philo->info->philo_number == 1)
    {
        pthread_mutex_lock(philo->left_fork);
        print_status("has taken a fork", philo);
        ft_sleep(philo->info->time_to_die + 1, philo->info);
        pthread_mutex_unlock(philo->left_fork);
        return;
    }
    
    // Avoid deadlock by ensuring consistent ordering
    if (philo->philo_id % 2 == 1)
    {
        pthread_mutex_lock(philo->left_fork);   
        print_status("has taken a fork", philo);
        pthread_mutex_lock(philo->right_fork);
        print_status("has taken a fork", philo);
    }
    else
    {
        pthread_mutex_lock(philo->right_fork);
        print_status("has taken a fork", philo);
        pthread_mutex_lock(philo->left_fork);
        print_status("has taken a fork", philo);
    }
}

void *philo_routine(void *arg)
{
    t_philo *philo = (t_philo *)arg;
    
    // Special handling for single philosopher
    if (philo->info->philo_number == 1)
    {
        take_forks(philo);
        return (NULL);
    }
    
    // Stagger start times to reduce initial contention
    if (philo->philo_id % 2 == 0)
        usleep(1000);
        
    while (alive(philo->info))
    {
        take_forks(philo);
        
        // Double-check we're still alive after acquiring forks
        if (!alive(philo->info))
        {
            put_forks(philo);
            break;
        }
        
        // Eating phase
        print_status("is eating", philo);
        pthread_mutex_lock(&philo->info->meal_lock);
        philo->last_meal = get_time();
        philo->meals_eaten++;
        pthread_mutex_unlock(&philo->info->meal_lock);
        
        ft_sleep(philo->info->time_to_eat, philo->info);
        put_forks(philo);
        
        // Check if simulation should continue
        if (!alive(philo->info))
            break;
            
        // Sleeping phase
        print_status("is sleeping", philo);
        ft_sleep(philo->info->time_to_sleep, philo->info);
        
        if (!alive(philo->info))
            break;
            
        // Thinking phase
        print_status("is thinking", philo);
    }
    return (NULL);
}

//=============================================================================
// main.c
//=============================================================================

#include "philo.h"

int join_pthread(t_philo_info *info)
{
    int index;

    index = -1;
    if (pthread_join(info->thread_safety, NULL))
        return (1);
    while (++index < info->philo_number)
    {
        if (pthread_join(info->philos[index].thread, NULL))
            return (1);
    }
    return (0);
}

int init_fork_philo(t_philo_info *info)
{
    int index;
    int next;

    index = -1;
    info->fork = malloc(sizeof(pthread_mutex_t) * info->philo_number);
    if (!info->fork)
        return (1);
    info->philos = malloc(sizeof(t_philo) * info->philo_number);
    if (!info->philos)
        return (free(info->fork), 1);
        
    // Initialize fork mutexes
    while (++index < info->philo_number)
    {
        if (pthread_mutex_init(&info->fork[index], NULL))
        {
            while (--index >= 0)
                pthread_mutex_destroy(&info->fork[index]);
            free(info->fork);
            free(info->philos);
            return (1);
        }
    }
    
    // Initialize control mutexes
    if (pthread_mutex_init(&info->die_lock, NULL) ||
        pthread_mutex_init(&info->write_lock, NULL) ||
        pthread_mutex_init(&info->meal_lock, NULL))
    {
        index = -1;
        while (++index < info->philo_number)
            pthread_mutex_destroy(&info->fork[index]);
        free(info->fork);
        free(info->philos);
        return (1);
    }
    
    // Initialize philosophers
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
    info->start_time = get_time();
    
    // Initialize last_meal for all philosophers
    while (++index < info->philo_number)
        info->philos[index].last_meal = info->start_time;
    
    // Create philosopher threads
    index = -1;
    while (++index < info->philo_number)
    {
        if (pthread_create(&info->philos[index].thread, NULL, philo_routine, &info->philos[index]))
        {
            write(2, "Error creating thread\n", 22);
            return (1);
        }
    }
    
    // Create monitor thread
    if (pthread_create(&info->thread_safety, NULL, thread_safety, info))
        return (1);   
    return (0);
}


//=============================================================================
// parsing.c
//=============================================================================

#include "philo.h"

int ft_atoi(const char *str)
{
    int result = 0;
    int i = 0;
    
    while (str[i] == ' ' || str[i] == '\t')
        i++;
    if (str[i] == '+')
        i++;
    while (str[i] >= '0' && str[i] <= '9')
    {
        result = result * 10 + (str[i] - '0');
        i++;
    }
    return (result);
}

int is_numeric(const char *str)
{
    int i = 0;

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

int pars_input(int ac, char **av, t_philo_info *philo)
{
    int i;

    i = 0;
    if (ac != 5 && ac != 6)
        return (1);
    while (++i < ac)
    {    
        if (!is_numeric(av[i]) || ft_atoi(av[i]) <= 0)
            return (1);
    }
    philo->philo_number = ft_atoi(av[1]);
    philo->time_to_die = ft_atoi(av[2]);
    philo->time_to_eat = ft_atoi(av[3]);
    philo->time_to_sleep = ft_atoi(av[4]);
    if (ac == 6)
        philo->must_eat = ft_atoi(av[5]);
    else
        philo->must_eat = -1;
    return (0);
}
int main(int ac, char **av)
{
    t_philo_info general_philo_info;

    memset(&general_philo_info, 0, sizeof(t_philo_info));
    
    if (pars_input(ac, av, &general_philo_info))
        return (write(2, "Invalid arguments\n", 18), 1);
        
    if (init_fork_philo(&general_philo_info))
        return (write(2, "Initialization error\n", 21), 1);
        
    if (pthread_creation(&general_philo_info))
    {
        ft_free(&general_philo_info);
        return (write(2, "Thread creation error\n", 22), 1);
    }
    
    if (join_pthread(&general_philo_info))
    {
        ft_free(&general_philo_info);
        return (write(2, "Thread join error\n", 18), 1);
    }
    
    ft_free(&general_philo_info);
    return (0);
}