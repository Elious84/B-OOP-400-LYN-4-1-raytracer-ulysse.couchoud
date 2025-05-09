/*
** EPITECH PROJECT, 2025
** Untitled (Workspace)
** File description:
** Camera
*/

#pragma once
#include "Include.hpp"
#include "Point3D.hpp"
#include "Vector3D.hpp"
#include "Ray.hpp"
#include "Rectangle3D.hpp"

namespace RayTracer {
    class Camera {
        public:
            Camera(math::Point3D origin = math::Point3D(0, 0, 0), Rectangle3D screen = Rectangle3D(math::Point3D(-1, -1, -1), math::Vector3D(2, 0, 0), math::Vector3D(0, 2, 0)));
            ~Camera();
            math::Point3D origin;
            Rectangle3D screen;
            RayTracer::Ray ray(double u, double v);
        protected:
        private:
    };
}
