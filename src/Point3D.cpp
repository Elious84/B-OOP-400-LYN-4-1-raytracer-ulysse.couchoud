/*
** EPITECH PROJECT, 2025
** Untitled (Workspace)
** File description:
** Point3D
*/

#include "../include/Point3D.hpp"

math::Point3D::Point3D(double x, double y, double z) : col()
{
    this->x = x;
    this->y = y;
    this->z = z;
}

Color::Color()
{
    r = 0;
    g = 0;
    b = 0;
}

Color::~Color()
{
}

math::Point3D::~Point3D()
{
}

math::Point3D math::Point3D::operator+(const math::Vector3D &vector)
{
    return math::Point3D(this->x + vector.x, this->y + vector.y, this->z + vector.z);
}

math::Point3D math::Point3D::operator+=(const math::Vector3D &vector)
{
    return math::Point3D(this->x += vector.x, this->y += vector.y, this->z += vector.z);
}

math::Point3D math::Point3D::operator*(const math::Vector3D &vector)
{
    return math::Point3D(this->x * vector.x, this->y * vector.y, this->z * vector.z);
}

math::Vector3D math::Point3D::operator-(const math::Point3D &point)
{
    return Vector3D(x - point.x, y - point.y, z - point.z);
}