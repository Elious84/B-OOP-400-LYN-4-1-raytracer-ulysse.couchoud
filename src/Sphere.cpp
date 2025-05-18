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
    this->texture = nullptr;
}

RayTracer::Sphere::~Sphere()
{
}

bool RayTracer::Sphere::hits(RayTracer::Ray ray)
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

        // Calculate UV coordinates for the intersection
        math::Vector3D normal = (intersection - _center).normalize();
        double u = 0.5 + (atan2(normal.z, normal.x) / (2 * M_PI));
        double v = 0.5 - (asin(normal.y) / M_PI);

        // Apply texture if available
        if (texture != nullptr) {
            u = std::clamp(u, 0.0, 1.0);
            v = std::clamp(v, 0.0, 1.0);
            int x = static_cast<int>(u * texture->getWidth());
            int y = static_cast<int>(v * texture->getHeight());

            if (x >= 0 && x < texture->getWidth() && y >= 0 && y < texture->getHeight()) {
                int index = y * texture->getWidth() + x;
                const math::Vector3D &pixelColor = this->_pixels[index];

                intersection.col = Color(ColorRGB(
                    static_cast<int>(pixelColor.x * 255),
                    static_cast<int>(pixelColor.y * 255),
                    static_cast<int>(pixelColor.z * 255)
                ));
            }
            else {
                 intersection.col = getColor();
            }
        } else {
            intersection.col = getColor();
        }

        return true;
    }
}

bool RayTracer::Sphere::hitsVerif(RayTracer::Ray ray)
{
    math::Vector3D oc = ray.origin - _center;

    double a = ray.direction.dot(ray.direction);
    double b = 2.0 * oc.dot(ray.direction);
    double c = oc.dot(oc) - (_radius * _radius);
    double discriminant = b * b - 4 * a * c;

    if (discriminant < 0)
        return false;
    else
        return true;
}

math::Vector3D RayTracer::Sphere::getIncidence()
{
    return intersection - _center;
}

math::Point3D RayTracer::Sphere::getCenter()
{
    return _center;
}

math::Point3D RayTracer::Sphere::getPosition()
{
    return _center;
}
