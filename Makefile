# push_swap Makefile
# Every source file is listed by name (Norm: no wildcard).
# Objects depend on push_swap.h, so changing the header rebuilds them,
# and the binary is only relinked when an object changed (no relink).

NAME		= push_swap

CC			= cc
CFLAGS		= -Wall -Wextra -Werror

SRCS		= main.c \
			  parse.c \
			  utils.c \
			  stack.c \
			  position.c \
			  disorder.c \
			  ops_swap.c \
			  ops_push.c \
			  ops_rotate.c \
			  ops_reverse.c \
			  sort_simple.c \
			  sort_medium.c \
			  sort_complex.c \
			  strategy.c \
			  bench.c

OBJS		= $(SRCS:.c=.o)

all: $(NAME)

$(NAME): $(OBJS)
	$(CC) $(CFLAGS) $(OBJS) -o $(NAME)

%.o: %.c push_swap.h
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -f $(OBJS)

fclean: clean
	rm -f $(NAME)

re: fclean all

.PHONY: all clean fclean re
