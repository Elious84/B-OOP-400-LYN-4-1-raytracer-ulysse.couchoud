/*
** EPITECH PROJECT, 2025
** Untitled (Workspace)
** File description:
** Light
*/

#pragma once
#include "Include.hpp"
#include "Point3D.hpp"
#include "Vector3D.hpp"
#include "Ray.hpp"
#include "Rectangle3D.hpp"

class Light {
    public:
        Light(math::Point3D origin);
        ~Light();

        void setOrigin(math::Point3D ori);
        math::Point3D getOrigin();

        void intensity_level(math::Point3D &intersection, math::Vector3D incidance);
    protected:
    private:
        math::Point3D _origin;
};
