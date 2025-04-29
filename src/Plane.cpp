/*
** EPITECH PROJECT, 2025
** Untitled (Workspace)
** File description:
** Plane
*/

#include "../include/Plane.hpp"

RayTracer::Plane::Plane(math::Point3D center, double radius)
{
    this->_center = center;
    this->_radius = radius;
}

RayTracer::Plane::~Plane()
{
}

bool RayTracer::Plane::hits(RayTracer::Ray ray)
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
        return true;
    }
}

bool RayTracer::Plane::hitsVerif(RayTracer::Ray ray)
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

math::Vector3D RayTracer::Plane::getIncidence()
{
    return intersection - _center;
}
