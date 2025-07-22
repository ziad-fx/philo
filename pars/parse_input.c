/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse_input.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: zyahansa <zyahansa@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/06 22:29:57 by zyahansa          #+#    #+#             */
/*   Updated: 2025/07/22 11:06:02 by zyahansa         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */


#include "philo.h"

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

int pars_input(int ac, char **av, t_philo_info *philo)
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
    philo->philo_number = ft_atoi(av[1]);
    philo->time_to_die = ft_atoi(av[2]);
    philo->time_to_eat = ft_atoi(av[3]);
    philo->time_to_sleep = ft_atoi(av[4]);
    if (ac == 6)
        philo->must_eat = ft_atoi(av[5]);
    else
        philo->must_eat = -1;
    return 0;
}