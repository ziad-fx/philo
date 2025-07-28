/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: zyahansa <zyahansa@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/05 14:51:38 by zyahansa          #+#    #+#             */
/*   Updated: 2025/07/28 11:53:20 by zyahansa         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */


#include "philo.h"

//   5 610 200 200 10
int join_pthread(t_philo_info *info)
{
    int index;

    index = -1;
    if (pthread_detach(info->thread_safety))
        return (1);
    while (++index < info->philo_number)
    {
        if (pthread_join(info->philos[index].thread, NULL))
            return (1);
    }
    return (0);
}
// 5 + 1 % 6 = 0
static void init_data(t_philo_info *info, int index)
{
    int next;
    info->philos[index].philo_id = index + 1;
    info->philos[index].meals_eaten = 0;
    info->philos[index].last_meal = 0;
    info->philos[index].left_fork = &info->fork[index];
    next = (index + 1) % info->philo_number;
    info->philos[index].right_fork = &info->fork[next];
    info->philos[index].info = info;
}

static int init_fork_philo_helper(t_philo_info *info)
{
    int index = -1;
    while (++index < info->philo_number)
    {
        if(pthread_mutex_init(&info->fork[index], NULL))// free the mutext created before
        {
            while (--index >= 0)
                pthread_mutex_destroy(&info->fork[index]);
            free(info->fork);
            free(info->philos);
            return (1);
        }
    }
    return (0);  
}
int  init_fork_philo(t_philo_info *info)
{
    int index;

    index = -1;
    info->fork = malloc(sizeof(pthread_mutex_t) * (info->philo_number));
    if (!info->fork)
        return (1);
    info->philos = malloc(sizeof(t_philo) * info->philo_number );
    if (!info->philos)
        return (free(info->fork),1);// free
    if (init_fork_philo_helper(info))
        return (1);
    if(pthread_mutex_init(&info->die_lock, NULL))
        return (1);//destroy forks
    if(pthread_mutex_init(&info->write_lock, NULL))
        return (1);//destroy forks
    if(pthread_mutex_init(&info->meal_lock, NULL))
        return (1);//free
    index = -1;
    while (++index < info->philo_number)
        init_data(info, index);
    info->someone_die = 0;
    info->start_time = 0;
    return (0);
}

int main(int ac, char **av)
{
    t_philo_info general_philo_info;

    memset(&general_philo_info, 0, sizeof(t_philo_info));
    if (pars_input(ac, av, &general_philo_info))
        return (write(2, "Error\n", 7), 1);
    if (init_fork_philo(&general_philo_info))
        return (write(2, "Error\n", 7), 1);
    if (pthread_creation(&general_philo_info))
    {
        ft_free(&general_philo_info);
        return (write(2, "Error\n", 7), 1);
    }
    if (join_pthread(&general_philo_info))
    {
        ft_free(&general_philo_info);
        return (write(2, "Error\n", 7), 1);
    }
    ft_free(&general_philo_info);
    return (0);
}
