/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_atoi.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: zyahansa <zyahansa@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/10/21 17:51:07 by zyahansa          #+#    #+#             */
/*   Updated: 2025/07/06 15:59:11 by zyahansa         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

static int	ft_checker(int c)
{
	if (c < 0)
		return (0);
	return (-1);
}

int	ft_atoi(const char *str)
{
	int		i;
	int		sign;
	long	res;
	long	checker;

	i = 0;
	sign = 1;
	res = 0;
	while (str[i] == ' ' || (str[i] >= 9 && str[i] <= 13))
		i++;
	if (str[i] == '+' || str[i] == '-')
	{
		if (str[i] == '-')
			sign = -1;
		i++;
	}
	while (str[i] >= '0' && str[i] <= '9')
	{
		checker = res;
		res = res * 10 + (str[i] - '0');
		if (res / 10 != checker)
			return (ft_checker(sign));
		i++;
	}
	return ((int)(sign * res));
}

static int	ft_counter(int n)
{
	int		i;
	long	counter;

	i = 0;
	counter = n;
	if (counter == 0)
		i++;
	if (counter < 0)
	{
		i++;
		counter = -counter;
	}
	while (counter > 0)
	{
		i++;
		counter /= 10;
	}
	return (i);
}

char	*ft_itoa(int n)
{
	char	*res;
	long	nb;
	int		len;

	nb = n;
	len = ft_counter(n);
	res = malloc(sizeof(char) * (len + 1));
	if (!res)
		return (NULL);
	if (nb == 0)
		res[0] = '0';
	res[len--] = '\0';
	if (nb < 0)
	{
		res[0] = '-';
		nb = -nb;
	}
	while (nb != 0)
	{
		res[len] = (nb % 10) + '0';
		nb /= 10;
		len--;
	}
	return (res);
}
