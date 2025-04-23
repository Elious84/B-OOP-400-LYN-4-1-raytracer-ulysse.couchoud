/*
** EPITECH PROJECT, 2025
** Untitled (Workspace)
** File description:
** Main
*/

#include "../include/Include.hpp"
#include "../include/Vector3D.hpp"
#include "../include/Point3D.hpp"
#include "../include/Sphere.hpp"
#include "../include/Ray.hpp"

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
    // --- Partie 1 : Tests sur Vector3D
    math::Vector3D v1(1, 2, 3);
    math::Vector3D v2(4, -5, 6);

    std::cout << "Dot product: " << v1.dot(v2) << std::endl;

    math::Vector3D result = v1 + v2;
    std::cout << "Addition result: (" << result.x << ", " << result.y << ", " << result.z << ")\n";

    result *= 2;
    std::cout << "After *= 2: (" << result.x << ", " << result.y << ", " << result.z << ")\n";

    std::cout << "Length of v1: " << v1.length() << std::endl;

    // --- Partie 2 : Test de Ray et Sphere
    math::Point3D rayOrigin(0, 0, -5);
    math::Vector3D rayDirection(0, 0, 1);
    RayTracer::Ray ray(rayOrigin, rayDirection);

    math::Point3D sphereCenter(0, 0, 0);
    double sphereRadius = 1.0;
    RayTracer::Sphere sphere(sphereCenter, sphereRadius);

    bool intersects = sphere.hits(ray);
    std::cout << "Ray intersects sphere? " << (intersects ? "Yes" : "No") << std::endl;

    return 0;
}
