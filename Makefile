##
## EPITECH PROJECT, 2025
## B-PDG-300-LYN-3-1-PDGD06-eloi.tisserand
## File description:
## Makefile
##

SRC = ./src/Main.cpp

OBJ = $(SRC:.cpp=.o)

NAME = raytracer

FLAGS = -std=c++20 -Wall -Wextra -Werror -g3

all: $(NAME)

$(NAME): $(OBJ)
	g++ $(FLAGS) -o $(NAME) $(OBJ)

clean:
	rm -f $(OBJ)

fclean: clean
	rm -f $(NAME)

re: fclean all