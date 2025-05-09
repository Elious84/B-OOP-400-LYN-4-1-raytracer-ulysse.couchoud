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
    this->_normal = normal;
    this->_center = math::Point3D(0, 0, position);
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
    double discriminant = (_position - _normal.dot(rayOriginVector)) / denom;

    if (discriminant <= 0){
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

    math::Vector3D rayOriginVector(ray.origin.x, ray.origin.y, ray.origin.z);
    double intersection = (_position - _normal.dot(rayOriginVector)) / denom;

    if (intersection <= 0){
        return false;
    } else {
        return true;
    }
}

math::Vector3D RayTracer::Plane::getIncidence()
{
    return intersection - _center;
}

math::Point3D RayTracer::Plane::getPosition()
{
    return _center;
}
