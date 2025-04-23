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
            Camera();
            ~Camera();
            math::Point3D origin;
            Rectangle3D screen;
            RayTracer::Ray ray(double u, double v);
        protected:
        private:
    };
}
