# **************************************************************************** #
#                                                                              #
#                                                         :::      ::::::::    #
#    Makefile                                           :+:      :+:    :+:    #
#                                                     +:+ +:+         +:+      #
#    By: aganz <aganz@student.42lausanne.ch>        +#+  +:+       +#+         #
#                                                 +#+#+#+#+#+   +#+            #
#    Created: 2026/11/16 22:24:18 by aganz             #+#    #+#              #
#    Updated: 2026/12/18 19:22:19 by aganz            ###   ########.fr        #
#                                                                              #
# **************************************************************************** #

NAME		=	cub3D

CC			=	cc

CFLAGS		=	-Wall -Wextra -Werror -std=gnu17 -MMD -MP

SRCS		=	src/main.c \
				src/init/init.c src/init/mlx_init.c src/init/texture_init.c \
				src/parsing/parse_file.c src/parsing/path_validation.c \
				src/parsing/map/map_utils.c src/parsing/map/map_validation.c \
				src/parsing/map/parse_map.c src/parsing/identifiers/colors.c  \
				src/parsing/identifiers/identifiers_utils.c \
				src/parsing/identifiers/parse_identifier.c \
				src/game/game_loop.c src/game/events.c src/game/player.c \
				src/render/draw.c src/render/raycast.c  src/render/render.c \
				src/exit/cleanup.c src/exit/free.c src/exit/game_exit.c \
				src/utils/utils.c src/utils/vector.c src/utils/time.c src/utils/vector_math.c \
				src/utils/raycast_utils.c

SRCS_BONUS	=	bonus/main_bonus.c \
				bonus/init/init_bonus.c bonus/init/mlx_init_bonus.c bonus/init/texture_init_bonus.c \
				bonus/parsing/parse_file_bonus.c bonus/parsing/path_validation_bonus.c \
				bonus/parsing/map/map_utils_bonus.c bonus/parsing/map/map_validation_bonus.c \
				bonus/parsing/map/parse_map_bonus.c bonus/parsing/identifiers/colors_bonus.c \
				bonus/parsing/identifiers/identifiers_utils_bonus.c bonus/parsing/map/door_bonus.c \
				bonus/parsing/map/sprite_bonus.c \
				bonus/parsing/identifiers/parse_identifier_bonus.c \
				bonus/game/game_loop_bonus.c bonus/game/events_bonus.c bonus/game/player_bonus.c \
				bonus/game/mouse_bonus.c \
				bonus/render/draw_bonus.c bonus/render/map/map_view_bonus.c bonus/render/map/map_bonus.c bonus/render/raycast_bonus.c \
				bonus/render/sprite_render_bonus.c bonus/render/sprite_render_utils_bonus.c \
				bonus/render/render_bonus.c bonus/exit/cleanup_bonus.c bonus/exit/free_bonus.c \
				bonus/exit/game_exit_bonus.c bonus/utils/utils_bonus.c bonus/utils/vector_bonus.c \
				bonus/utils/vector_math_bonus.c bonus/utils/time_bonus.c bonus/utils/raycast_utils_bonus.c

OBJS_DIR	=	obj/

OBJS_BONUS =	$(addprefix $(OBJS_DIR), $(SRCS_BONUS:.c=.o))

OBJS		=	$(addprefix $(OBJS_DIR), $(SRCS:.c=.o))

DEPS		=	$(OBJS:.o=.d) $(OBJS_BONUS:.o=.d)

LIBFT_DIR	=	libft/

LIBFT		=	$(LIBFT_DIR)libft.a

MLX_DIR		=	mlx/

MLX			=	$(MLX_DIR)libmlx.a

INCLUDES	=	-I.

MAP = maps/valid/v01_basic.cub

all: $(NAME)

$(NAME): .mandatory

.mandatory: $(LIBFT) $(MLX) $(OBJS)
	$(CC) $(CFLAGS) $(OBJS) $(LIBFT) -L$(MLX_DIR) -lmlx -lXext -lX11 -lm -o $(NAME)
	rm -f .bonus
	touch .mandatory

$(LIBFT):
	$(MAKE) -C $(LIBFT_DIR)

$(MLX):
	$(MAKE) -C $(MLX_DIR) CC="cc -std=gnu17"

$(OBJS_DIR)%.o: %.c
	mkdir -p $(dir $@)
	$(CC) $(CFLAGS) $(INCLUDES) -c $< -o $@

clean:
	$(MAKE) -C $(LIBFT_DIR) clean
	$(MAKE) -C $(MLX_DIR) clean
	rm -rf $(OBJS_DIR)

fclean: clean
	$(MAKE) -C $(LIBFT_DIR) fclean
	rm -f $(NAME) .mandatory .bonus

re: fclean all

bonus: .bonus

.bonus: $(LIBFT) $(MLX) $(OBJS_BONUS)
	$(CC) $(CFLAGS) $(OBJS_BONUS) $(LIBFT) -L$(MLX_DIR) -lmlx -lXext -lX11 -lm -o $(NAME)
	rm -f .mandatory
	touch .bonus

valgrind: $(NAME)
	valgrind --leak-check=full --show-leak-kinds=all --track-fds=yes ./$(NAME) $(MAP)

.PHONY: all clean fclean re bonus valgrind

-include $(DEPS)