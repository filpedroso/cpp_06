# **************************************************************************** #
#                                                                              #
#                                                         :::      ::::::::    #
#    Makefile                                           :+:      :+:    :+:    #
#                                                     +:+ +:+         +:+      #
#    By: fpedroso <fpedroso@student.42sp.org.br>    +#+  +:+       +#+         #
#                                                 +#+#+#+#+#+   +#+            #
#    Created: 2026/12/05 16:26:46 by fpedroso          #+#    #+#              #
#    Updated: 2026/12/05 17:20:08 by fpedroso         ###   ########.fr        #
#                                                                              #
# **************************************************************************** #

NAME = serialize
CC = c++
CPPFLAGS = -Wall -Wextra -Werror -std=c++98

FILES = main.cpp			\
		Data.cpp		\
		Serializer.cpp	\

OBJ = $(FILES:.cpp=.o)
DEP = $(FILES:.cpp=.d)

%.o: %.cpp
	$(CC) $(CPPFLAGS) -MMD -MP -c $< -o $@

$(NAME): $(OBJ)
	$(CC) $(CPPFLAGS) $(OBJ) -o $(NAME)


all: $(NAME)

clean:
	rm -f $(OBJ) $(DEP)

fclean: clean
	rm -f $(NAME)

re: fclean all

.PHONY: all clean fclean re

-include $(DEP)
