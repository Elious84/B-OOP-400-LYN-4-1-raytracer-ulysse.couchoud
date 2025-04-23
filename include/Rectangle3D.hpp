/*
** EPITECH PROJECT, 2025
** Untitled (Workspace)
** File description:
** Rectangle3D
*/

#pragma once
#include "Include.hpp"
#include "Point3D.hpp"
#include "Vector3D.hpp"

class Rectangle3D {
    public:
        Rectangle3D(math::Point3D origin, math::Vector3D bottom_side, math::Vector3D left_side);
        ~Rectangle3D();
        math::Point3D pointAt(double u, double v);
        math::Point3D origin;
        math::Vector3D bottom_side;
        math::Vector3D left_side;
    protected:
    private:
};
