/*
** EPITECH PROJECT, 2025
** Untitled (Workspace)
** File description:
** Ray
*/

#include "../include/Ray.hpp"

RayTracer::Ray::Ray()
{
}

RayTracer::Ray::Ray(math::Point3D origin, math::Vector3D direction)
{
    this->origin = origin;
    this->direction = direction;
}

RayTracer::Ray::~Ray()
{
}
