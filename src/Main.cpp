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
    std::cout << "P3\n" << 1000 << " " << 1000 << "\n255\n";

    RayTracer::Camera cam;
    Light light(math::Point3D(3, -1, -3));
    RayTracer::Sphere sphere1(math::Point3D(0, 0.2, -1), 0.3);
    sphere1.setColor(Color(ColorRGB(255, 0, 0)));
    //RayTracer::Sphere sphere2(math::Point3D(0 , -0.5 , -1), 0.2);
    for (std::size_t y = 0; y < 1000; y++) {
        for (std::size_t x = 0; x < 1000; x++) {
            math::Point3D shadow_intersection;
            double u = static_cast<double>(x) / 999.0;
            double v = static_cast<double>(y) / 999.0;
            RayTracer::Ray cam_r = cam.ray(u, v);
            if (sphere1.hits(cam_r)){
                //if (sphere1.hitsVerif(RayTracer::Ray(sphere1.getIntersection(), (light.getOrigin() - sphere1.getIntersection()))))
                //    write_color(math::Vector3D(0, 0, 0));
                //else {
                    light.intensity_level(sphere1.getIntersection(), sphere1.getIncidence());
                    math::Point3D pt = sphere1.getIntersection();
                    write_color(math::Vector3D(pt.col._color._r, pt.col._color._g, pt.col._color._b));
                //}
            } else {
                write_color(math::Vector3D(255, 0, 255));
            }
        }
    }
}
