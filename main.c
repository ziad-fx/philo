/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: zyahansa <zyahansa@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/05 14:51:38 by zyahansa          #+#    #+#             */
/*   Updated: 2025/07/10 16:30:37 by zyahansa         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */


#include "philo.h"

int main(int ac, char **av)
{
    t_philo_info philo;
    
    if (pars_input(ac, av, &philo))
        return (write(2, "Error\n", 7), 1);
    if (init_fork_philo(&philo))
        return (1);
    return (0);
}
