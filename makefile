# **************************************************************************** #
#                                   Makefile                                   #
# **************************************************************************** #

NAME	= pipex
CC		= cc
CFLAGS	= -Wall -Wextra -Werror -Iincludes
RM		= rm -f

SRC_DIR	= src
OBJ_DIR	= obj

SRC		= $(SRC_DIR)/main.c \
		  $(SRC_DIR)/pipex.c \
		  $(SRC_DIR)/path_utils.c
OBJ		= $(SRC:.c=.o)

LIBFT_DIR = lib
LIB	= $(LIBFT_DIR)/libft.a

$(NAME): $(OBJ) $(LIB)
	$(CC) $(CFLAGS) $(OBJ) -L$(LIBFT_DIR) -lft -o $(NAME)

$(LIB):
	$(MAKE) -C $(LIBFT_DIR)

all: $(NAME)

clean:
	$(MAKE) -C $(LIBFT_DIR) clean
	$(RM) $(OBJ)

fclean: clean
	$(MAKE) -C $(LIBFT_DIR) fclean
	$(RM) $(NAME)

re: fclean all

.PHONY: all clean fclean re
