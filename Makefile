NAME		= menu
TEST_NAME	= testes

CC			= gcc
CFLAGS		= -Wall -Wextra -Werror -O2 -std=c11 -Iincludes

RB_SRCS		= srcs/rbtree/rbtree_init.c \
			  srcs/rbtree/rbtree_rotate.c \
			  srcs/rbtree/rbtree_insert.c \
			  srcs/rbtree/rbtree_delete.c \
			  srcs/rbtree/rbtree_query.c \
			  srcs/rbtree/rbtree_print.c \
			  srcs/rbtree/rbtree_verify.c \
			  srcs/rbtree/rbtree_io.c

ABB_SRCS	= srcs/abb/abb.c
MENU_SRCS	= srcs/menu/main.c
TEST_SRCS	= tests/testes.c

RB_OBJS		= $(RB_SRCS:.c=.o)
ABB_OBJS	= $(ABB_SRCS:.c=.o)
MENU_OBJS	= $(MENU_SRCS:.c=.o)
TEST_OBJS	= $(TEST_SRCS:.c=.o)

all: $(NAME) $(TEST_NAME)

$(NAME): $(RB_OBJS) $(MENU_OBJS)
	$(CC) $(CFLAGS) $(RB_OBJS) $(MENU_OBJS) -o $(NAME)

$(TEST_NAME): $(RB_OBJS) $(ABB_OBJS) $(TEST_OBJS)
	$(CC) $(CFLAGS) $(RB_OBJS) $(ABB_OBJS) $(TEST_OBJS) -o $(TEST_NAME)

%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

run: $(NAME)
	./$(NAME)

bench: $(TEST_NAME)
	./$(TEST_NAME)

clean:
	rm -f $(RB_OBJS) $(ABB_OBJS) $(MENU_OBJS) $(TEST_OBJS) *.bin

fclean: clean
	rm -f $(NAME) $(TEST_NAME)

re: fclean all

.PHONY: all run bench clean fclean re
