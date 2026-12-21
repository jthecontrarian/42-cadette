# **************************************************************************** #
#                                                                              #
#                                                         :::      ::::::::    #
#    Makefile                                           :+:      :+:    :+:    #
#                                                     +:+ +:+         +:+      #
#    By: jelau <jelau@student.42kl.edu.my>          +#+  +:+       +#+         #
#                                                 +#+#+#+#+#+   +#+            #
#    Created: 2026/12/12 22:03:55 by jelau             #+#    #+#              #
#    Updated: 2026/12/18 14:04:00 by jelau            ###   ########.fr        #
#                                                                              #
# **************************************************************************** #

NAME	= push_swap
CC		= cc
CFLAGS	= -Wall -Wextra -Werror
INC		= -I. -Ilibft -Ift_printf

LIBFT	= libft/libft.a
PRINTF	= ft_printf/libftprintf.a

SRCS	= main.c \
		sort_mini.c \
		sort_chunk.c \
		sort_minmax.c \
		sort_radix.c \
		sort_adaptive.c \
		sort_utils.c \
		operations_rr.c \
		operations_rrr.c \
		operations_sp.c \
		bench.c \
		parse_number.c \
		parse_flag.c \
		disorder.c \
		helpers.c
OBJS	= $(SRCS:.c=.o)

all: $(NAME)

$(NAME): $(OBJS) $(LIBFT) $(PRINTF)
	$(CC) $(CFLAGS) $(OBJS) $(PRINTF) $(LIBFT) -o $(NAME)

%.o: %.c push_swap.h libft/libft.h ft_printf/ft_printf.h
	$(CC) $(CFLAGS) $(INC) -c $< -o $@

$(LIBFT): FORCE
	$(MAKE) -C libft

$(PRINTF): FORCE
	$(MAKE) -C ft_printf

clean:
	$(MAKE) -C libft clean
	$(MAKE) -C ft_printf clean
	rm -f $(OBJS)

fclean: clean
	$(MAKE) -C libft fclean
	$(MAKE) -C ft_printf fclean
	rm -f $(NAME)

re: fclean all

FORCE: 

.PHONY: all clean fclean re FORCE