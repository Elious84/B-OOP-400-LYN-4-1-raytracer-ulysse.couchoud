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
	./src/Cone.cpp\
	./src/Point3D.cpp\
	./src/Rectangle3D.cpp\
	./src/RectangleForms.cpp\
	./src/InfiniteCone.cpp\
	./src/TriangularPrism.cpp\
	./src/InfiniteCylinder.cpp\
	./src/SierpinskiPyramid.cpp\
	./src/Camera.cpp\
	./src/Cylinder.cpp\
	./src/AForms.cpp\
	./src/Plane.cpp\
	./src/Color.cpp\
	./src/light/Torch.cpp\
	./src/light/ALight.cpp\
	./src/AMaterials.cpp\
    ./src/Parsing.cpp\
	./src/Texture.cpp\

OBJ_DIR = build
OBJ = $(SRC:./src/%.cpp=$(OBJ_DIR)/%.o)

NAME = raytracer

FLAGS = -std=c++20 -Wall -Wextra -g3

all: $(NAME)

$(NAME): $(OBJ)
	g++ $(FLAGS) -o $(NAME) $(OBJ) -lconfig++

$(OBJ_DIR)/%.o: ./src/%.cpp
	@mkdir -p $(dir $@)
	g++ $(FLAGS) -c $< -o $@

clean:
	rm -rf $(OBJ_DIR)

fclean: clean
	rm -f $(NAME)

re: fclean all

.PHONY: all clean fclean re