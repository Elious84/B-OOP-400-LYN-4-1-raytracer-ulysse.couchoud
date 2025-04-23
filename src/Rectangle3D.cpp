/*
** EPITECH PROJECT, 2025
** Untitled (Workspace)
** File description:
** Rectangle3D
*/

#include "../include/Rectangle3D.hpp"

Rectangle3D::Rectangle3D(math::Point3D origin, math::Vector3D bottom_side, math::Vector3D left_side)
{
    this->bottom_side = bottom_side;
    this->origin = origin;
    this->left_side = left_side;
}

Rectangle3D::~Rectangle3D()
{
}

math::Point3D Rectangle3D::pointAt(double u, double v)
{
    math::Vector3D vector1 = bottom_side * u;
    math::Vector3D vector2 = left_side * v;

    math::Point3D result = origin + vector1 + vector2;

    return result;
}
