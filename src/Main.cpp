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
#include "../include/Camera.hpp"
#include "../include/Rectangle3D.hpp"
#include "../include/Light.hpp"

void printHelp()
{
    std::cout << "USAGE: ./raytracor <SCENE_FILE>" << std::endl;
    std::cout << "  SCENE_FILE: scene configuration" << std::endl;
}

void write_color(math::Vector3D color)
{
    int r = static_cast<int>(color.x);
    int g = static_cast<int>(color.y);
    int b = static_cast<int>(color.z);

    std::cout << r << " " << g << " " << b << std::endl;
}

math::Vector3D normalize(const math::Vector3D &v) {
    double length = std::sqrt(v.dot(v));
    return v / length;
}

int main()
{
    std::cout << "P3\n" << 300 << " " << 300 << "\n255\n";

    RayTracer::Camera cam;
    Light light(math::Point3D(0, 5, -1));
    RayTracer::Sphere sphere1(math::Point3D(0 , 0, -1), 0.2);
    //RayTracer::Sphere sphere2(math::Point3D(0 , -0.5 , -1), 0.2);
    for (std::size_t y = 0; y < 300; y++) {
        for (std::size_t x = 0; x < 300; x++) {
            math::Point3D intersection;
            math::Point3D shadow_intersection;
            double u = static_cast<double>(x) / 299.0;
            double v = static_cast<double>(y) / 299.0;
            RayTracer::Ray cam_r = cam.ray(u, v);
            if (sphere1.hits(cam_r, intersection)){
                write_color(math::Vector3D(intersection.col.r, intersection.col.g, intersection.col.b));
            //} else if (sphere2.hits(cam_r, intersection)){
            //    write_color(math::Vector3D(intersection.col.r, intersection.col.g, intersection.col.b));
            } else {
                write_color(math::Vector3D(100, 100, 100));
            }
        }
    }
}
