/*
** EPITECH PROJECT, 2025
** Untitled (Workspace)
** File description:
** Main
*/

#include "../include/Include.hpp"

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
    return 0;
}
