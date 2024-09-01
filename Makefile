# **************************************************************************** #
#                                                                              #
#                                                         :::      ::::::::    #
#    Makefile                                           :+:      :+:    :+:    #
#                                                     +:+ +:+         +:+      #
#    By: srodrigo <srodrigo@student.42.fr>          +#+  +:+       +#+         #
#                                                 +#+#+#+#+#+   +#+            #
#    Created: 2024/03/21 11:02:43 by algarrig          #+#    #+#              #
#    Updated: 2024/09/01 21:36:05 by algarrig         ###   ########.fr        #
#                                                                              #
# **************************************************************************** #

NAME	= cub3d
DBNAME	= db_$(NAME)
CC		= gcc
CFLAGS	= -Wall -Wextra -Werror
DBFLAGS	= $(CFLAGS) -ggdb3
LFT		= libft.a
DBLFT	= dblibft.a
MLX		= libmlx.a
LFTDIR	= libft
MLXDIR	= minilibx-linux
LDLIB	= -lft -lmlx -lXext -lX11 -lm -L$(LFTDIR) -L$(MLXDIR)
MAKE 	= make --no-print-directory

files = \
  cleaners/clean_config.c \
  cub3d.c \
  file_parser/extract_wall_textures.c \
  file_parser/file_parser.c \
  file_parser/file_parser_config_util.c \
  file_parser/file_parser_map_util.c \
  file_parser/file_parser_map_util_util.c \
  key_handlers/key_handlers.c \
  render/render.c \
  render/render_pov.c \
  render/render_grid.c \
  render/render_grid_bg.c \
  render/render_line.c \
  render/bresenham.c \
  render/render_utils.c \
  render/ray.c \
  render/dda.c \
  render/render_pov_column.c \
  utils/utils.c
# mainfiles


SRCDIR	= src
SRC		= $(addprefix $(SRCDIR)/,$(files))
OBJ		= $(SRC:.c=.o)

.PHONY: all clean fclean re debug

.SILENT:

all: $(NAME)

debug: re $(DBNAME)

$(NAME): $(OBJ) $(LFTDIR)/$(LFT) $(MLXDIR)/$(MLX)
	$(CC) $(CFLAGS) $^ $(LDLIB) -o $@

$(DBNAME): $(SRC) $(LFTDIR)/$(DBLFT) $(MLXDIR)/$(MLX)
	$(CC) $(DBFLAGS) $^ $(LDLIB) -o $@

$(LFTDIR)/$(LFT): $(LFTDIR)
	$(MAKE) -C $(LFTDIR)

$(LFTDIR)/$(DBLFT): $(LFTDIR)
	$(MAKE) $(DBLFT) -C $(LFTDIR)

$(MLXDIR)/$(MLX):
	$(MAKE) -C $(MLXDIR)

clean:
	$(RM) $(OBJ)
	$(MAKE) clean -C $(LFTDIR)
	$(MAKE) clean -C $(MLXDIR)
	
fclean: clean
	$(MAKE) fclean -C $(LFTDIR)
	$(RM) $(NAME) $(DBNAME)

re: fclean all
