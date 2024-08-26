# **************************************************************************** #
#                                                                              #
#                                                         :::      ::::::::    #
#    Makefile                                           :+:      :+:    :+:    #
#                                                     +:+ +:+         +:+      #
#    By: srodrigo <srodrigo@student.42.fr>          +#+  +:+       +#+         #
#                                                 +#+#+#+#+#+   +#+            #
#    Created: 2024/03/21 11:02:43 by algarrig          #+#    #+#              #
#    Updated: 2024/08/26 19:15:36 by algarrig         ###   ########.fr        #
#                                                                              #
# **************************************************************************** #

NAME	= cub3d
DBNAME	= db_$(NAME)
CC		= gcc
CFLAGS	= -Wall -Wextra -Werror
DBFLAGS	= $(CFLAGS) -ggdb3
LFT		= libft.a
DBLFT	= dblibft.a
LFTDIR	= libft
LDLIB	= -lft -L$(LFTDIR)
MAKE 	= make --no-print-directory

files = \
  cleaners/clean_config.c \
  cub3d.c \
  file_parser/file_parser.c \
  file_parser/file_parser_config_util.c \
  file_parser/file_parser_map_util.c \
  file_parser/file_parser_map_util_util.c \
# mainfiles


SRCDIR	= src
SRC		= $(addprefix $(SRCDIR)/,$(files))
OBJ		= $(SRC:.c=.o)

.PHONY: all clean fclean re debug

.SILENT:

all: $(NAME)

debug: re $(DBNAME)

$(NAME): $(OBJ) $(LFTDIR)/$(LFT)
	$(CC) $(CFLAGS) $^ $(LDLIB) -o $@

$(DBNAME): $(SRC) $(LFTDIR)/$(DBLFT)
	$(CC) $(DBFLAGS) $^ $(LDLIB) -o $@

$(LFTDIR)/$(LFT): $(LFTDIR)
	$(MAKE) -C $(LFTDIR)

$(LFTDIR)/$(DBLFT): $(LFTDIR)
	$(MAKE) $(DBLFT) -C $(LFTDIR)

clean:
	$(RM) $(OBJ)
	$(MAKE) clean -C $(LFTDIR)
	
fclean: clean
	$(MAKE) fclean -C $(LFTDIR)
	$(RM) $(NAME) $(DBNAME)

re: fclean all
