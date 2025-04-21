/*
** EPITECH PROJECT, 2025
** Untitled (Workspace)
** File description:
** Main
*/

#include "../include/Include.hpp"
#include "../include/Vector3D.hpp"

void printHelp()
{
    std::cout << "USAGE: ./raytracor <SCENE_FILE>" << std::endl;
    std::cout << "  SCENE_FILE: scene configuration" << std::endl;
}

int main(int argc, char **argv)
{
    // if (argc != 2){
    //     std::cerr << "Incorrect number of arguments." << std::endl;
    //     return 84;
    // }
    if (std::string(argv[1]) == "-help") {
        printHelp();
        return 0;
    }
    math::Vector3D vector1(1, 2, 3);
    math::Vector3D vector2(1, 2, 3);

    math::Vector3D vector_result(9, 9, 3);
    vector_result += vector2;

    std::cout << vector_result.length() << std::endl;

    std::cout << vector_result.x << std::endl;
    std::cout << vector_result.y << std::endl;
    std::cout << vector_result.z << std::endl;
    return 0;
}
