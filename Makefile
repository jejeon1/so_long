# **************************************************************************** #
#                                                                              #
#                                                         :::      ::::::::    #
#    Makefile                                           :+:      :+:    :+:    #
#                                                     +:+ +:+         +:+      #
#    By: jejeon <jejeon@student.42.fr>              +#+  +:+       +#+         #
#                                                 +#+#+#+#+#+   +#+            #
#    Created: 2025/08/09 10:01:12 by jejeon            #+#    #+#              #
#    Updated: 2025/08/11 16:40:19 by jejeon           ###   ########.fr        #
#                                                                              #
# **************************************************************************** #

NAME = so_long

SRCS = main.c check_as.c map.c check_map.c dfs.c free.c utils.c start_game.c \
	get_next_line/get_next_line.c get_next_line/get_next_line_utils.c key.c
OBJS = $(SRCS:.c=.o)

CC = cc
RM = rm -f

MLX_DIR = ./minilibx-linux
MLX_INC = -I$(MLX_DIR)
MLX_LIB = -L$(MLX_DIR) -lmlx -lXext -lX11 -lm -lbsd

CFLAGS = -g -Wall -Wextra -Werror -I. $(MLX_INC)

all: $(NAME)

$(NAME): $(OBJS) $(MLX_DIR)/libmlx.a
	$(CC) $(OBJS) -o $(NAME) $(MLX_LIB)

$(MLX_DIR)/libmlx.a:
	$(MAKE) -C $(MLX_DIR)

%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	$(RM) $(OBJS)
	$(MAKE) -C $(MLX_DIR) clean

fclean: clean
	$(RM) $(NAME)

re: fclean all

.PHONY: all clean fclean re