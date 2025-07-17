/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_lstclear.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: zyahansa <zyahansa@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/11/15 21:17:43 by zyahansa          #+#    #+#             */
/*   Updated: 2025/07/06 15:54:06 by zyahansa         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

void	ft_lstclear(t_env**lst, void (*del)(void *))
{
	t_env	*tmp;
	t_env	*suiv;

	if (!lst || !del)
		return ;
	tmp = *lst;
	while (tmp)
	{
		suiv = tmp->next;
		del(tmp->name);
		free(tmp);
		tmp = suiv;
	}
	*lst = NULL;
}
