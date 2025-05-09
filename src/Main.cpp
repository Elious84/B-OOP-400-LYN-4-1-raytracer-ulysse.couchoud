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
#include "../include/Parsing.hpp"
#include "../include/Cylinder.hpp"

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

int main(int argc, char **argv)
{
    std::cout << "P3\n" << 1000 << " " << 1000 << "\n255\n";

    // Torch light(math::Point3D(0, 2, 0));

    Parsing parsing(argv[1]);
    parsing.openfile();

    std::vector<RayTracer::Sphere> spheres = parsing.getSpheres();
    std::vector<RayTracer::Plane> planes = parsing.getPlanes();
    std::vector<Torch> points = parsing.getLightPoints();

    RayTracer::Cylinder cylinder(math::Point3D(0, -0.5, -1), 0.3, 0.2);
    cylinder.setColor(Color(ColorRGB(0, 0, 255)));

    for (std::size_t y = 0; y < parsing.getWinHeight(); y++) {
        for (std::size_t x = 0; x < parsing.getWinWidth(); x++) {
            double u = static_cast<double>(x) / 999.0;
            double v = static_cast<double>(y) / 999.0;
            RayTracer::Ray cam_r = parsing.getCam().ray(u, v);

            bool hit = false;
            for (std::size_t k = 0; k < spheres.size(); k++){
                if (spheres[k].hits(cam_r)) {
                    AMaterials sphereMaterial = AMaterials::Ceramic();
                    // Get intersection point and normal
                    math::Point3D hitPoint = spheres[k].getIntersection();
                    math::Vector3D normal = spheres[k].getIncidence();
                    normal = normal * (1.0 / normal.length());
                    // Calculate view direction (from intersection to camera)
                    math::Vector3D viewDir = hitPoint - parsing.getCam().origin;
                    viewDir = viewDir * (1.0 / viewDir.length());

                    // Calculate Phong lighting
                    sphereMaterial.setColor(spheres[k].getColor()._color);
                    Color finalColor = points[0].calculatePhong(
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
                    hit = true;
                    break;
                }
            }
            if (hit)
                continue;
            for (std::size_t k = 0; k < planes.size(); k++){
                if (planes[k].hits(cam_r)){
                    for (std::size_t i = 0; i < points.size(); i++){
                        points[i].intensity_level(planes[k].getIntersection(), planes[k].getIncidence());
                    }
                    math::Point3D pt = planes[k].getIntersection();
                    RayTracer::Ray toLight(planes[k].getIntersection(), points[0].getOrigin() - planes[k].getIntersection());
                    if (planes[k].hitsVerif(toLight)){
                        write_color(math::Vector3D(0, 0, 0));
                    } else
                    write_color(math::Vector3D(pt.col._color._r, pt.col._color._g, pt.col._color._b));
                    hit = true;
                    break;
                }
            }
            if (!hit){
                write_color(math::Vector3D(0, 0, 20));
            }
        }
    }
    return 0;
}
