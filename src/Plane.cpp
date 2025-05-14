/*
** EPITECH PROJECT, 2025
** Untitled (Workspace)
** File description:
** Plane
*/

#include "../include/Plane.hpp"

RayTracer::Plane::Plane(math::Point3D point, math::Vector3D normal)
{
    this->_point = point;
    this->_normal = normal;
}

RayTracer::Plane::~Plane()
{
}

bool RayTracer::Plane::hits(RayTracer::Ray ray)
{
    double denom = this->_normal.dot(ray.direction);
    if (denom == 0)
        return false;

    // Calculate vector from ray origin to point on plane
    math::Vector3D rayToPoint = _point - ray.origin;

    // Calculate intersection parameter
    double discriminant = _normal.dot(rayToPoint) / denom;

    if (discriminant <= 0) {
        return false;
    } else {
        intersection = ray.origin + ray.direction * discriminant;
        intersection.col = getColor();
        return true;
    }
}

bool RayTracer::Plane::hitsVerif(RayTracer::Ray ray)
{
    double denom = this->_normal.dot(ray.direction);
    if (denom == 0)
        return false;

    // Calculate vector from ray origin to point on plane
    math::Vector3D rayToPoint = _point - ray.origin;

    // Calculate intersection parameter
    double intersection = _normal.dot(rayToPoint) / denom;

    if (intersection <= 0) {
        return false;
    } else {
        return true;
    }
}

math::Vector3D RayTracer::Plane::getIncidence()
{
    return _normal;
}

math::Point3D RayTracer::Plane::getPosition()
{
    return _point;
}
