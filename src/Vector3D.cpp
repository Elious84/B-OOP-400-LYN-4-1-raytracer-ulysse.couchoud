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

double math::Vector3D::length()
{
    return sqrt((this->x * this->x) + (this->y * this->y) + (this->z * this->z));
}

math::Vector3D::~Vector3D()
{
}

math::Vector3D math::Vector3D::operator+(const Vector3D &vector) const
{
    return math::Vector3D(this->x + vector.x, this->y + vector.y, this->z + vector.z);
}

math::Vector3D math::Vector3D::operator+=(const Vector3D &vector)
{
    return math::Vector3D(this->x += vector.x, this->y += vector.y, this->z += vector.z);
}

math::Vector3D math::Vector3D::operator-(const Vector3D &vector) const
{
    return math::Vector3D(this->x - vector.x, this->y - vector.y, this->z - vector.z);
}

math::Vector3D math::Vector3D::operator-=(const Vector3D &vector)
{
    return math::Vector3D(this->x -= vector.x, this->y -= vector.y, this->z -= vector.z);
}

math::Vector3D math::Vector3D::operator*(const Vector3D &vector) const
{
    return math::Vector3D(this->x * vector.x, this->y * vector.y, this->z * vector.z);
}

math::Vector3D math::Vector3D::operator*=(const Vector3D &vector)
{
    return math::Vector3D(this->x *= vector.x, this->y *= vector.y, this->z *= vector.z);
}

math::Vector3D math::Vector3D::operator/(const Vector3D &vector) const
{
    return math::Vector3D(this->x / vector.x, this->y / vector.y, this->z / vector.z);
}

math::Vector3D math::Vector3D::operator*(const double value) const
{
    return math::Vector3D(this->x * value, this->y * value, this->z * value);
}

math::Vector3D math::Vector3D::operator*=(const double value)
{
    return math::Vector3D(this->x *= value, this->y *= value, this->z *= value);
}

math::Vector3D math::Vector3D::operator/(const double value) const
{
    return math::Vector3D(this->x / value, this->y / value, this->z / value);
}

math::Vector3D math::Vector3D::operator/=(const double value)
{
    return math::Vector3D(this->x /= value, this->y /= value, this->z /= value);
}

double math::Vector3D::dot(const math::Vector3D &vector) const
{
    return (this->x * vector.x) + (y * vector.y) + (z * vector.z);
}

math::Vector3D math::Vector3D::normalize() const
{
    double norme = sqrt(x * x + y * y + z * z);
    if (norme == 0)
        return math::Vector3D(0, 0, 0);
    return math::Vector3D(this->x / norme, this->y / norme, this->z / norme);
}
