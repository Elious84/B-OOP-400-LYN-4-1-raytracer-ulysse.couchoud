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
#include "../include/Cone.hpp"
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

bool collision(RayTracer::Ray ray, std::vector<IForms*> forms, std::size_t self, math::Point3D light)
{
    for (std::size_t i = 0; i < forms.size(); i++) {
        if (i == self) {
            continue;
        }
        if (ray.direction.length() > (forms[i]->getPosition() - light).length())
            if (forms[i]->hitsVerif(ray)) {
                return true;
            }
    }
    return false;
}

bool check_forms(RayTracer::Ray ray, std::vector<IForms*> forms, math::Point3D cam_org, std::vector<Torch> light)
{
    for (std::size_t i = 0; i < forms.size(); i++) {
        IForms *form = forms[i];
        if (form->hits(ray)) {
            if (collision(RayTracer::Ray(form->getIntersection(), light[0].getOrigin() - form->getIntersection()), forms, i, light[0].getOrigin())){
                write_color(math::Vector3D(0, 0, 0));
                return true;
            }
            math::Point3D hitPoint = form->getIntersection();
            math::Vector3D normal = form->getIncidence();
            normal = normal * (1.0 / normal.length());
            math::Vector3D viewDir = hitPoint - cam_org;
            viewDir = viewDir * (1.0 / viewDir.length());
            Color finalColor = light[0].calculatePhong(
                hitPoint,
                normal,
                viewDir,
                form->getMaterial()
            );
            write_color(math::Vector3D(
                finalColor._color._r,
                finalColor._color._g,
                finalColor._color._b
            ));
            return true;
        }
    }
    return false;
}

int main(int argc, char **argv)
{
    if (argc != 2) {
        printHelp();
        return 84;
    }
    Parsing parsing(argv[1]);
    parsing.openfile();

    std::vector<RayTracer::Sphere> spheres = parsing.getSpheres();
    std::vector<RayTracer::Plane> planes = parsing.getPlanes();
    std::vector<RayTracer::Cone> cones = parsing.getCones();
    std::vector<Torch> points = parsing.getLightPoints();

    RayTracer::Cylinder cylinder(math::Point3D(0.4, -0.5, -1.0), 0.2, 0.3);
    cylinder.setColor(Color(ColorRGB(255, 255, 0)));
    cylinder.setMaterial(AMaterials::Ceramic());
    cylinder.getMaterial().setColor(ColorRGB(255, 255, 0));

    std::vector<IForms *> forms;
    for (std::size_t i = 0; i < spheres.size(); i++) {
        forms.push_back(&spheres[i]);
    }
    for (std::size_t i = 0; i < cones.size(); i++) {
        forms.push_back(&cones[i]);
    }
    for (std::size_t i = 0; i < planes.size(); i++) {
        forms.push_back(&planes[i]);
    }
    forms.push_back(&cylinder);

    std::cout << "P3\n" << parsing.getWinWidth() << " " << parsing.getWinHeight() << "\n255\n";
    for (std::size_t y = 0; y < parsing.getWinHeight(); y++) {
        for (std::size_t x = 0; x < parsing.getWinWidth(); x++) {
            double u = static_cast<double>(x) / parsing.getWinWidth();
            double v = static_cast<double>(y) / parsing.getWinHeight();
            RayTracer::Ray cam_r = parsing.getCam().ray(u, v);

            if (!check_forms(cam_r, forms, parsing.getCam().origin, points)) {
                write_color(math::Vector3D(0, 0, 255));
            }
        }
    }
    return 0;
}
