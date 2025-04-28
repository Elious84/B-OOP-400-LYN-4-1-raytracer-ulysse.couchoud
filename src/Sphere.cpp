/*
** EPITECH PROJECT, 2025
** Untitled (Workspace)
** File description:
** Sphere
*/

#include "../include/Sphere.hpp"
#include <bits/algorithmfwd.h>

RayTracer::Sphere::Sphere(math::Point3D center, double radius)
{
    this->_center = center;
    this->_radius = radius;
}

RayTracer::Sphere::~Sphere()
{
}

bool RayTracer::Sphere::hits(RayTracer::Ray ray, math::Point3D &intersection)
{
    math::Vector3D oc = ray.origin - _center;

    double a = ray.direction.dot(ray.direction);
    double b = 2.0 * oc.dot(ray.direction);
    double c = oc.dot(oc) - (_radius * _radius);
    double discriminant = b * b - 4 * a * c;

    if (discriminant < 0)
        return false;
    else {
        double t1 = (-b - sqrt(discriminant)) / (2 * a);
        double t2 = (-b + sqrt(discriminant)) / (2 * a);
        double t = (t1 > 0) ? t1 : t2;
        intersection = ray.origin + ray.direction * t;
        math::Vector3D inci = intersection - _center;
        double scalaire = abs(inci.dot(ray.direction));
        double norme_inci = sqrt(inci.x * inci.x + inci.y * inci.y + inci.z * inci.z);
        double norme_ray = sqrt(ray.direction.x * ray.direction.x + ray.direction.y * ray.direction.y + ray.direction.z * ray.direction.z);
        if (norme_inci == 0 || norme_ray == 0) {
            std::cerr << "Error: norme_inci or norme_ray is zero, division by zero avoided." << std::endl;
            return false;
        }

        double cos_value = scalaire / (norme_inci * norme_ray);
        cos_value = std::clamp(cos_value, -1.0, 1.0);

        double angle = acos(cos_value);
        angle *= 180 / M_PI;

        //std::cout << "ray.direction: (" << ray.direction.x << ", " << ray.direction.y << ", " << ray.direction.z << ")" << std::endl;
        //std::cout << "inci: (" << inci.x << ", " << inci.y << ", " << inci.z << ")" << std::endl;
        //std::cout << "scalaire: " << scalaire << ", norme_inci: " << norme_inci << ", norme_ray: " << norme_ray << std::endl;
        //std::cout << "cos_value: " << cos_value << ", angle: " << angle << std::endl;
        //std::cout << "\n\n";

        intersection.col.r = 255 - abs(180 - (angle * 4));
        intersection.col.g = 255 - abs(180 - (angle * 4));
        intersection.col.b = 255 - abs(180 - (angle * 4));
        return true;
    }
}
