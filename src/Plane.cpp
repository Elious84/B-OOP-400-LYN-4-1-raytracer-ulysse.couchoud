/*
** EPITECH PROJECT, 2025
** Untitled (Workspace)
** File description:
** Plane
*/

#include "../include/Plane.hpp"

RayTracer::Plane::Plane(double position, math::Vector3D normal)
{
    this->_position = position;
    this->_normal = normal.normalize();
}

RayTracer::Plane::~Plane()
{
}

bool RayTracer::Plane::hits(RayTracer::Ray ray)
{
    double denom = this->_normal.dot(ray.direction);
    if (denom == 0)
        return false;

    math::Vector3D rayOriginVector(ray.origin.x, ray.origin.y, ray.origin.z);

    double intersection = (_position - _normal.dot(rayOriginVector)) / denom;

    //std::cout << "Intersection: " << intersection << std::endl;
    math::Point3D hitPoint = ray.origin + ray.direction * intersection;
    if (intersection <= 0){
        return false;
    } else {
        return true;
    }
}

bool RayTracer::Plane::hitsVerif(RayTracer::Ray ray)
{
    auto intersection = (this->_center - ray.origin) * this->_normal / (ray.direction * this->_normal);
    return false;
}

math::Vector3D RayTracer::Plane::getIncidence()
{
    return intersection - _center;
}
