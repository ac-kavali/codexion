CC = cc
CFLAGS = -g -Wall -Werror -Wextra
THREAD_FLAG = -pthread
NAME = codexion

SRCS = main.c check_arguments.c simulation.c scheduler.c coder_actions.c utils.c
OBJS = $(SRCS:.c=.o)

all: $(NAME)

$(NAME): $(OBJS)
	@$(CC) $(CFLAGS) $(THREAD_FLAG) $^ -o $@
	@echo Finished "$(NAME)"

%.o: %.c codexion.h
	@$(CC) $(CFLAGS) $(THREAD_FLAG) -c $< -o $@

clean:
	@rm -f $(OBJS)
	@echo Removed Object files

fclean: clean
	@rm -f $(NAME)
	@echo Removed "$(NAME)"

re: fclean all

.PHONY: all clean fclean re
