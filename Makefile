##
## EPITECH PROJECT, 2025
## B-PDG-300-LYN-3-1-PDGD06-eloi.tisserand
## File description:
## Makefile
##

SRC = ./src/Main.cpp\
	./src/Vector3D.cpp\
	./src/Ray.cpp\
	./src/Sphere.cpp\
	./src/Point3D.cpp\
	./src/Rectangle3D.cpp\
	./src/Camera.cpp\
	./src/Light.cpp\
	./src/AForms.cpp\
	./src/Plane.cpp\
	./src/Color.cpp\

OBJ_DIR = build
OBJ = $(SRC:./src/%.cpp=$(OBJ_DIR)/%.o)

NAME = raytracer

FLAGS = -std=c++20 -Wall -Wextra -g3

all: $(NAME)

$(NAME): $(OBJ)
	g++ $(FLAGS) -o $(NAME) $(OBJ)

$(OBJ_DIR)/%.o: ./src/%.cpp
	@mkdir -p $(OBJ_DIR)
	g++ $(FLAGS) -c $< -o $@

clean:
	rm -f $(OBJ)

fclean: clean
	rm -f $(NAME)

re: fclean all