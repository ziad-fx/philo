CC = cc
CFLAGS = -Wall -Werror -Wextra -g #-fsanitize=thread
CFLAGS += -Iinclude
SRCS = \
	main.c \
	pars/init.c \
	pars/parse_input.c \
	pars/utils1.c \
	Libft/ft_atoi.c \
	Libft/ft_alpha.c \
	Libft/ft_putchar_fd.c \
	Libft/ft_putnbr_fd.c \
	Libft/ft_putstr_fd.c \
	Libft/ft_split.c \
	Libft/ft_strchr.c \
	Libft/ft_strdup.c \
	Libft/ft_strjoin.c \
	Libft/ft_strlen.c \
	Libft/ft_strncmp.c \
	Libft/ft_strrchr.c \
	Libft/ft_strtrim.c \
	Libft/ft_substr.c


OBJS = $(SRCS:.c=.o)
NAME = philo

all: $(NAME)

$(NAME): $(OBJS)
	$(CC) $(CFLAGS) $(OBJS) $(LDFLAGS) $(LIBS_TO_LINK) -o $(NAME)

%.o: %.c include/philo.h
	$(CC) $(CFLAGS) $(INCLUDES) -c $< -o $@

clean:
	rm -f $(OBJS)

fclean: clean
	rm -f $(NAME)

re: fclean all
