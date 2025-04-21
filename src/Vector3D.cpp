/*
** EPITECH PROJECT, 2025
** Untitled (Workspace)
** File description:
** Vector3D
*/

#include "../include/Vector3D.hpp"

math::Vector3D::Vector3D(double x, double y, double z)
{
    this->x = x;
    this->y = y;
    this->z = z;
}

std::size_t math::Vector3D::length()
{
    return sqrt(this->x * this->y * this->z);
}

math::Vector3D::~Vector3D()
{
}

math::Vector3D math::Vector3D::operator+(const Vector3D &vector)
{
    return math::Vector3D(this->x + vector.x, this->y + vector.y, this->z + vector.z);
}

math::Vector3D math::Vector3D::operator+=(const Vector3D &vector)
{
    return math::Vector3D(this->x += vector.x, this->y += vector.y, this->z += vector.z);
}

math::Vector3D math::Vector3D::operator-(const Vector3D &vector)
{
    return math::Vector3D(this->x - vector.x, this->y - vector.y, this->z - vector.z);
}

math::Vector3D math::Vector3D::operator-=(const Vector3D &vector)
{
    return math::Vector3D(this->x -= vector.x, this->y -= vector.y, this->z -= vector.z);
}

math::Vector3D math::Vector3D::operator*(const Vector3D &vector)
{
    return math::Vector3D(this->x * vector.x, this->y * vector.y, this->z * vector.z);
}

math::Vector3D math::Vector3D::operator*=(const Vector3D &vector)
{
    return math::Vector3D(this->x *= vector.x, this->y *= vector.y, this->z *= vector.z);
}

math::Vector3D math::Vector3D::operator*(const double value)
{
    return math::Vector3D(this->x * value, this->y * value, this->z * value);
}

math::Vector3D math::Vector3D::operator*=(const double value)
{
    return math::Vector3D(this->x *= value, this->y *= value, this->z *= value);
}

math::Vector3D math::Vector3D::operator/(const double value)
{
    return math::Vector3D(this->x / value, this->y /= value, this->z /= value);
}

math::Vector3D math::Vector3D::operator/=(const double value)
{
    return math::Vector3D(this->x /= value, this->y /= value, this->z /= value);
}

math::Vector3D dott(math::Vector3D vector1, math::Vector3D vector2)
{
    return math::Vector3D((vector1.x * vector2.x) + (vector1.y * vector2.y) + (vector1.z * vector2.z));
}