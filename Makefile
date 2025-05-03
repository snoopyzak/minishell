NAME = minishell

# Compiler and flags
CC = cc
CFLAGS = -Wall -Wextra -Werror

# Directories
LIBFT_DIR = libft
GNL_DIR = get_next_line
PARSER_DIR = parser

# Source files
SRC = $(PARSER_DIR)/main.c
OBJ = $(SRC:.c=.o)

# Libraries
LIBFT = $(LIBFT_DIR)/libft.a
GNL_SRC = $(GNL_DIR)/get_next_line.c $(GNL_DIR)/get_next_line_utils.c
GNL_OBJ = $(GNL_SRC:.c=.o)

# Headers
INCLUDES = -I$(LIBFT_DIR) -I$(GNL_DIR) -I$(PARSER_DIR)

# Rules
all: $(NAME)

$(NAME): $(OBJ) $(GNL_OBJ) $(LIBFT)
	$(CC) $(CFLAGS) $(OBJ) $(GNL_OBJ) $(LIBFT) -o $(NAME)

%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@ $(INCLUDES)

$(LIBFT):
	$(MAKE) -C $(LIBFT_DIR)

clean:
	$(MAKE) -C $(LIBFT_DIR) clean
	rm -f $(OBJ) $(GNL_OBJ)

fclean: clean
	$(MAKE) -C $(LIBFT_DIR) fclean
	rm -f $(NAME)

re: fclean all
