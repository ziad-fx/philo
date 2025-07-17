/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_lstnew.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: zyahansa <zyahansa@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/11/09 14:50:02 by zyahansa          #+#    #+#             */
/*   Updated: 2025/07/06 16:00:08 by zyahansa         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

t_env	*ft_lstnew(char *name, char *value, int apperence)
{
	t_env	*element;

	element = malloc(sizeof(t_env));
	if (!element)
		return (NULL);
	element->full_path_line = ft_strjoin(ft_strjoin(name, "="), value);
	element->name = name;
	element->value = value;
	element->apperence = apperence;
	element->next = NULL;
	return (element);
}

t_env	*ft_lstnew1(char *name, char *value, int apperence)
{
	t_env	*element;

	element = malloc(sizeof(t_env));
	if (!element)
		return (NULL);
	element->full_path_line = ft_strjoin1(ft_strjoin1(name, "="), value);
	element->name = name;
	element->value = value;
	element->apperence = apperence;
	element->next = NULL;
	return (element);
}
