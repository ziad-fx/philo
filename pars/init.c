/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: zyahansa <zyahansa@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/06 22:31:20 by zyahansa          #+#    #+#             */
/*   Updated: 2025/07/22 11:49:15 by zyahansa         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"


// int philo_routine()
// {

// }

int init_fork_philo(t_philo_info *info)
{
    int index;
    int next;

    index = -1;
    info->fork = malloc(sizeof(pthread_mutex_t) * (info->philo_number));
    if (!info->fork)
        return (1);
    info->philos = malloc(sizeof(t_philo) * info->philo_number );
    if (!info->philos)
        return (1);// free
    while (++index < info->philo_number)
    {
        if(pthread_mutex_init(&info->fork[index], NULL))
            return (1);
    }
    if(pthread_mutex_init(&info->write_lock, NULL))
        return (1);//destroy forks
    if(pthread_mutex_init(&info->meal_lock, NULL))
        return (1);//free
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










// int init_fork_philo(t_philo_info *info)
// {
//     int index;
//     int next;

//     index = -1;
//     // 1. Initialize fork mutexes
//     info->fork = malloc(sizeof(pthread_mutex_t) * info->philo_number);
//     if (!info->fork)
//         return (1);
//     while (++index < info->philo_number)
//     {
//         if (pthread_mutex_init(&info->fork[index], NULL))
//             return (free(info->fork), 1);
//     }

//     // 2. Initialize additional mutexes
//     if (pthread_mutex_init(&info->write_lock, NULL))
//         return (destroy_forks(info, index), 1);
//     if (pthread_mutex_init(&info->meal_lock, NULL))
//     {
//         pthread_mutex_destroy(&info->write_lock);
//         return (destroy_forks(info, info->philo_number), 1);
//     }

//     // 3. Initialize philosophers
//     info->philos = malloc(sizeof(t_philo) * info->philo_number);
//     if (!info->philos)
//     {
//         pthread_mutex_destroy(&info->write_lock);
//         pthread_mutex_destroy(&info->meal_lock);
//         return (destroy_forks(info, info->philo_number), 1);
//     }

//     // 4. Set up philosopher data
//     index = -1;
//     while (++index < info->philo_number)
//     {
//         info->philos[index].philo_id = index + 1;
//         info->philos[index].meals_eaten = 0;
//         info->philos[index].last_meal = 0; // Will be set when simulation starts
//         info->philos[index].left_fork = &info->fork[index];
//         next = (index + 1) % info->philo_number;
//         info->philos[index].right_fork = &info->fork[next];
//         info->philos[index].info = info;
//     }
    
//     // 5. Initialize simulation control variables
//     info->someone_die = 0;
//     info->start_time = 0; // Will be set when simulation starts
    
//     return (0);
// }

// Helper function to clean up forks if initialization fails
// static int destroy_forks(t_philo_info *info, int count)
// {
//     int i;

//     i = -1;
//     while (++i < count)
//         pthread_mutex_destroy(&info->fork[i]);
//     free(info->fork);
//     return (1);
// }




#include "philo.h"

/* ================== UTILS ================== */
long get_current_time(void)
{
    struct timeval tv;
    gettimeofday(&tv, NULL);
    return (tv.tv_sec * 1000) + (tv.tv_usec / 1000);
}

void smart_sleep(long time, t_philo_info *info)
{
    long start = get_current_time();
    while (!info->someone_died && (get_current_time() - start < time))
        usleep(100);
}

void print_status(t_philo *philo, char *status)
{
    pthread_mutex_lock(&philo->info->write_lock);
    if (!philo->info->someone_died)
    {
        printf("%ld %d %s\n", 
              get_current_time() - philo->info->start_time,
              philo->id, status);
    }
    pthread_mutex_unlock(&philo->info->write_lock);
}

/* ================== INIT ================== */
int init_philo(t_philo_info *info)
{
    int i;

    info->philos = malloc(sizeof(t_philo) * info->philo_num);
    if (!info->philos)
        return (1);
    i = -1;
    while (++i < info->philo_num)
    {
        info->philos[i].id = i + 1;
        info->philos[i].meals_eaten = 0;
        info->philos[i].last_meal = 0;
        info->philos[i].left_fork = &info->forks[i];
        info->philos[i].right_fork = &info->forks[(i + 1) % info->philo_num];
        info->philos[i].info = info;
    }
    return (0);
}

int init_forks(t_philo_info *info)
{
    int i;

    info->forks = malloc(sizeof(pthread_mutex_t) * info->philo_num);
    if (!info->forks)
        return (1);
    i = -1;
    while (++i < info->philo_num)
        if (pthread_mutex_init(&info->forks[i], NULL))
            return (1);
    if (pthread_mutex_init(&info->write_lock, NULL)) // free the mutext created before
        return (1);
    if (pthread_mutex_init(&info->meal_lock, NULL))  // free the mutext created before
        return (1); 
    return (0);
}

/* ================== ROUTINES ================== */
void *philo_routine(void *arg)
{
    t_philo *philo = (t_philo *)arg;

    if (philo->id % 2 == 0)
        usleep(philo->info->time_to_eat);

    while (!philo->info->someone_died)
    {
        pthread_mutex_lock(philo->left_fork);
        print_status(philo, "has taken a fork");

        if (philo->info->philo_num == 1)
        {
            smart_sleep(philo->info->time_to_die, philo->info);
            pthread_mutex_unlock(philo->left_fork);
            return (NULL);
        }

        pthread_mutex_lock(philo->right_fork);
        print_status(philo, "has taken a fork");

        print_status(philo, "is eating");
        
        pthread_mutex_lock(&philo->info->meal_lock);
        philo->last_meal = get_current_time();
        philo->meals_eaten++;
        pthread_mutex_unlock(&philo->info->meal_lock);

        smart_sleep(philo->info->time_to_eat, philo->info);
        
        pthread_mutex_unlock(philo->left_fork);
        pthread_mutex_unlock(philo->right_fork);

        print_status(philo, "is sleeping");
        smart_sleep(philo->info->time_to_sleep, philo->info);
        print_status(philo, "is thinking");
    }
    return (NULL);
}

void *monitor_routine(void *arg)
{
    t_philo_info *info = (t_philo_info *)arg;
    int i;
    int all_ate;
    //die_lock                                                                                                                                                                                                                                                                                                  
    while (!info->someone_died)
    {
        all_ate = 1;
        i = -1;
        while (++i < info->philo_num)
        {
            pthread_mutex_lock(&info->meal_lock);
            if (get_current_time() - info->philos[i].last_meal > info->time_to_die)
            {
                print_status(&info->philos[i], "died");
                //die_lock
                info->someone_died = 1;
                pthread_mutex_unlock(&info->meal_lock);
                return (NULL);
            }
            if (info->must_eat != -1 && info->philos[i].meals_eaten < info->must_eat)
                all_ate = 0;
            pthread_mutex_unlock(&info->meal_lock);
        }
        if (info->must_eat != -1 && all_ate)
        {
            pthread_mutex_lock(inf);
            //die_lock
            info->someone_died = 1; // create a mutex for this
            return (NULL);
        }
    }
    return (NULL);
}

/* ================== THREAD MGMT ================== */
int launch_threads(t_philo_info *info)
{
    int i;

    info->start_time = get_current_time();
    i = -1;
    while (++i < info->philo_num)
    {

        info->philos[i].last_meal = info->start_time;
        if (pthread_create(&info->philos[i].thread, NULL,
                philo_routine, &info->philos[i])) // create a protection
            return (1);
    }
    if (pthread_create(&info->monitor, NULL, monitor_routine, info)) // create a protection
        return (1);
    return (0);
}

int join_threads(t_philo_info *info)
{
    int i;

    if (pthread_join(info->monitor, NULL))
        return (1);
    i = -1;
    while (++i < info->philo_num)
        if (pthread_join(info->philos[i].thread, NULL)) // create a protection
            return (1);
    return (0);
}

/* ================== MAIN ================== */
int main(int ac, char **av)
{
    t_philo_info info;

    if (parse_input(ac, av, &info))
        return (error_exit("Invalid arguments"));
    if (init_forks(&info) || init_philo(&info))
        return (error_exit("Initialization failed"));
    if (launch_threads(&info))
        return (error_exit("Thread creation failed"));
    if (join_threads(&info))
        return (error_exit("Thread joining failed"));
    // destry mutex
    free(info.forks);
    free(info.philos);
    return (0);
}