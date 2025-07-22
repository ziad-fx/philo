#ifndef PHILO
# define PHILO


#include <stdio.h>
#include <pthread.h>
#include <stdio.h>
#include <unistd.h>
#include <stdlib.h>
#include <sys/time.h>

typedef struct s_philo_info
{
    int time_to_die;
    int time_to_eat;
    int time_to_sleep;
    int philo_number;
    int must_eat;
    int start_time;
    int someone_die; 
    pthread_mutex_t die_lock;
    pthread_mutex_t *fork;
    pthread_mutex_t write_lock; //ensures only one philosopher can print at a time
    pthread_mutex_t meal_lock;
    pthread_t monitor;
    struct s_philo *philos;
    

}   t_philo_info;

typedef struct  s_philo
{
    int philo_id;
    int meals_eaten;
    int last_meal;

    pthread_mutex_t *left_fork;
    pthread_mutex_t *right_fork;
    pthread_t thread;
    t_philo_info *info;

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
// t_env			*ft_lstnew(char *name, char *value, int apperence);
// void			ft_lstadd_front(t_env**lst, t_env *new);
// int				ft_lstsize(t_env**lst);
// t_env			*ft_lstlast(t_env*lst);
// void			ft_lstadd_back(t_env**lst, t_env *new);
// void			ft_lstdelone(t_env*lst, void (*del)(void *));
// void			ft_lstclear(t_env**lst, void (*del)(void *));
// void			ft_lstiter(t_env*lst, void (*f)(void *));
int				ft_isalpha(int c);
int				ft_isdigit(int c);
int				ft_isalnum(int c);
char			*ft_itoa(int n);

int main(int ac, char **av);
int pars_input(int ac, char **av, t_philo_info *philo);
int	is_numeric(const char *str);
int init_fork_philo(t_philo_info *info);

#endif







