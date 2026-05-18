NAME = philo

SRC_DIR = src/

SRCS =	$(SRC_DIR)philo.c $(SRC_DIR)philo_utils.c $(SRC_DIR)routine.c $(SRC_DIR)init_struct.c $(SRC_DIR)eat_n_sleep.c

OBJS = $(SRCS:.c=.o)

INCLUDE_DIR = includes

CC = cc
CFLAGS = -Wall -Wextra -Werror -I$(INCLUDE_DIR) 

all: $(NAME)

$(NAME): $(OBJS)
	$(CC) $(CFLAGS) -o $(NAME) $(OBJS)

%.o: %.c $(INCLUDE_DIR)/philo.h
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -f $(OBJS)

fclean: clean
	rm -f $(NAME)

re: fclean all

.PHONY: all clean fclean re
