NAME = philo_bonus

CC = cc
CFLAGS = -Wall -Werror -Wextra

SRCS= init.c \
		main.c\
		routine.c \
		utils.c \
		atoi_utils.c

OBJS = $(SRCS:.c=.o)

all: $(NAME)

$(NAME): $(OBJS)
	$(CC) $(CFLAGS) -o $(NAME) $(OBJS)

clean:
	rm -f $(OBJS)

fclean: clean
	rm -f $(NAME)

re: fclean all