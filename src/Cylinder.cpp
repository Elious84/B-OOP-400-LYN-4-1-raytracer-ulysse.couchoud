/*
** EPITECH PROJECT, 2025
** Untitled (Workspace)
** File description:
** Cylinder
*/

#include "../include/Cylinder.hpp"

RayTracer::Cylinder::Cylinder(math::Point3D center, double radius, double height)
{
    this->_center = center;
    this->_radius = radius;
    this->_height = height;
}

RayTracer::Cylinder::~Cylinder()
{
}

bool RayTracer::Cylinder::hits(RayTracer::Ray ray)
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
        intersection.col = getColor();
        return true;
    }
}

bool RayTracer::Cylinder::hitsVerif(RayTracer::Ray ray)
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

math::Vector3D RayTracer::Cylinder::getIncidence()
{
    return intersection - _center;
}

math::Point3D RayTracer::Cylinder::getPosition()
{
    return _center;
}
