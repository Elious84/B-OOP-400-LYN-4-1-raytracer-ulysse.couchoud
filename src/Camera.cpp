/*
** EPITECH PROJECT, 2025
** Untitled (Workspace)
** File description:
** Camera
*/

#include "../include/Camera.hpp"

RayTracer::Camera::Camera(math::Point3D origin, Rectangle3D screen) : origin(origin), screen(screen)
{
}

RayTracer::Camera::~Camera()
{
}

RayTracer::Ray RayTracer::Camera::ray(double u, double v)
{
    math::Point3D point = this->screen.pointAt(u, v);
    math::Vector3D direction = point - this->origin;

    return RayTracer::Ray(this->origin, direction);
}
