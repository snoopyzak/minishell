NAME = minishell

# Compiler and flags
CC = cc
CFLAGS = -Wall -Wextra -Werror -fsanitize=address

# Directories
LIBFT_DIR = libft
GNL_DIR = get_next_line
PARSER_DIR = parser

# Source files
PARSER_SRC = $(wildcard $(PARSER_DIR)/*.c)
GNL_SRC = $(GNL_DIR)/get_next_line.c $(GNL_DIR)/get_next_line_utils.c
SRC = $(PARSER_SRC) $(GNL_SRC)

OBJ = $(SRC:.c=.o)

# Headers
INCLUDES = -I$(LIBFT_DIR) -I$(GNL_DIR) -I$(PARSER_DIR)

# Rules
all: $(NAME)

$(NAME): $(OBJ) $(LIBFT_DIR)/libft.a
	$(CC) $(CFLAGS) $(OBJ) $(LIBFT_DIR)/libft.a -o $(NAME)

%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@ $(INCLUDES)

$(LIBFT_DIR)/libft.a:
	$(MAKE) -C $(LIBFT_DIR)

clean:
	$(MAKE) -C $(LIBFT_DIR) clean
	rm -f $(OBJ)

fclean: clean
	$(MAKE) -C $(LIBFT_DIR) fclean
	rm -f $(NAME)

re: fclean all
