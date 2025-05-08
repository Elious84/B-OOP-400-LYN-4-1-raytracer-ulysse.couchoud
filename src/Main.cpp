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
#include "../include/Torch.hpp"
#include "../include/Plane.hpp"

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

    // Create material for sphere with emphasis on red diffuse
    AMaterials sphereMaterial = AMaterials::Ceramic();

    // Adjust light position for better red gradient
    Torch light(math::Point3D(0, 2, 0));

    // Setup scene objects
    RayTracer::Sphere sphere1(math::Point3D(0, 0, -1), 0.3);
    sphere1.setColor(Color(ColorRGB(255, 0, 0)));

    RayTracer::Plane border(0.5, math::Vector3D(1, 0, 0));

    for (std::size_t y = 0; y < 1000; y++) {
        for (std::size_t x = 0; x < 1000; x++) {
            double u = static_cast<double>(x) / 999.0;
            double v = static_cast<double>(y) / 999.0;
            RayTracer::Ray cam_r = cam.ray(u, v);

            if (sphere1.hits(cam_r)) {
                // Get intersection point and normal
                math::Point3D hitPoint = sphere1.getIntersection();
                math::Vector3D normal = sphere1.getIncidence();
                normal = normal * -1.0;
                normal = normal * (1.0 / normal.length());
                // Calculate view direction (from intersection to camera)
                math::Vector3D viewDir = cam.origin - hitPoint;
                viewDir = viewDir * (1.0 / viewDir.length());

                // Calculate Phong lighting
                sphereMaterial.setColor(sphere1.getColor()._color);
                Color finalColor = light.calculatePhong(
                    hitPoint,
                    normal,
                    viewDir,
                    sphereMaterial
                );

                // Write the calculated color
                write_color(math::Vector3D(
                    finalColor._color._r,
                    finalColor._color._g,
                    finalColor._color._b
                ));
            } else if (border.hits(cam_r)) {
                write_color(math::Vector3D(0, 0, 255));
            } else {
                write_color(math::Vector3D(255, 0, 255)); // Background color
            }
        }
    }
    return 0;
}
