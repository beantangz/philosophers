NAME = philo

CC = cc
CFLAGS = -Wall -Werror -Wextra

SRCS= init.c \
		main.c\
		routine.c \
		utils.c \
		utils2.c

OBJS = $(SRCS:.c=.o)

all: $(NAME)

$(NAME): $(OBJS)
	$(CC) $(CFLAGS) -o $(NAME) $(OBJS)

clean:
	rm -f $(OBJS)

fclean: clean
	rm -f $(NAME)

re: fclean all