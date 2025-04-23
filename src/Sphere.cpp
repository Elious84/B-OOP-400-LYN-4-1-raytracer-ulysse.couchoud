/*
** EPITECH PROJECT, 2025
** Untitled (Workspace)
** File description:
** Sphere
*/

#include "../include/Sphere.hpp"

RayTracer::Sphere::Sphere(math::Point3D center, double radius)
{
    this->_center = center;
    this->_radius = radius;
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

    return discriminant >= 0;
}
