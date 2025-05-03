NAME = minishell

CC = cc
CFLAGS = -Wall -Wextra -Werror

# Directories
SRC_DIR = parser
LIBFT_DIR = libft
GNL_DIR = get_next_line

# Files
SRC_FILES = main.c tokenizer.c simple_parser.c error_handling.c helper_func.c signals.c
SRCS = $(addprefix $(SRC_DIR)/, $(SRC_FILES))
OBJS = $(SRCS:.c=.o)

LIBFT = $(LIBFT_DIR)/libft.a
INCLUDES = -I$(SRC_DIR) -I$(LIBFT_DIR) -I$(GNL_DIR)

# Rules
all: $(NAME)

$(LIBFT):
	make -C $(LIBFT_DIR)

$(NAME): $(LIBFT) $(OBJS)
	$(CC) $(CFLAGS) $(OBJS) $(LIBFT) -o $(NAME)

clean:
	make -C $(LIBFT_DIR) clean
	rm -f $(OBJS)

fclean: clean
	make -C $(LIBFT_DIR) fclean
	rm -f $(NAME)

re: fclean all

.PHONY: all clean fclean re
