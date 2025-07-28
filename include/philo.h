/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   philo.h                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: zyahansa <zyahansa@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/28 13:49:37 by zyahansa          #+#    #+#             */
/*   Updated: 2025/07/28 13:52:51 by zyahansa         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PHILO
# define PHILO

#include <pthread.h>
#include <unistd.h>
#include <stdio.h>
#include <stdlib.h>
#include <sys/time.h>
#include <string.h>

typedef struct s_philo_info
{
	long			start_time;
	int				philo_number;
	int				time_to_eat;
	int				time_to_sleep;
	int				must_eat;
	int				time_to_die;
	int				someone_die; 
	pthread_mutex_t	die_lock;
	pthread_mutex_t	meal_lock;
	pthread_mutex_t	write_lock; //ensures only one philosopher can print at a time
	pthread_mutex_t	*fork;
	struct s_philo	*philos;
	pthread_t		thread_safety;
}   t_philo_info;

typedef struct  s_philo
{
	pthread_t		thread;
	pthread_mutex_t	*left_fork;
	int				philo_id;
	pthread_mutex_t	*right_fork;
	long			last_meal;
	int				meals_eaten;
	t_philo_info	*info;
}   t_philo;

int				ft_atoi(const char *str);
char			*ft_strchr(const char *s, int c);
size_t			ft_strlen(const char *str);
int				ft_strncmp(const char *s1, const char *s2, size_t n);
int				ft_strcmp(char *s1, char *s2);
char			*ft_strrchr(const char *s, int c);
char			*substr(char *str, int *len, char c);
char			*ft_strdup(char *s1);
char			*ft_strjoin(char const *s1, char const *s2);
char			**ft_split(const char *s, char c);
void			ft_putchar_fd(char c, int fd);
void			ft_putnbr_fd(int n, int fd);
void			ft_putstr_fd(char *s, int fd);
void			ft_bzero(void *s, size_t n);
char			*ft_strtrim(char *s1, char *set);
void			freemyhomie(char **str);
int				ft_isalpha(int c);
int				ft_isdigit(int c);
int				ft_isalnum(int c);
char			*ft_itoa(int n);

int				main(int ac, char **av);
int				pars_input(int ac, char **av, t_philo_info *philo);
int				is_numeric(const char *str);
int				init_fork_philo(t_philo_info *info);
int				pthread_creation(t_philo_info *info);
void			*thread_safety(void *arg);
long			get_time();
void			*philo_routine(void *arg);
int				alive(t_philo_info *info);
void			take_forks(t_philo *philo);
void			put_forks(t_philo *philo);
void			ft_free(t_philo_info *info);
int				alive(t_philo_info *info);
void			print_status(char *string, t_philo *philo);
void			ft_sleep(long time_to, t_philo_info *info);
int				join_pthread(t_philo_info *info);
void			*one_philo_case(t_philo *philo);
void			someone_die(t_philo_info *info, int index);
void			all_ate(t_philo_info *info);
void			free_mutex(t_philo_info *info, int flag);
int				check_die(t_philo_info *info, int index, int *all_eat);
void			sleep_thinks(t_philo *philo);

#endif




