/*
** EPITECH PROJECT, 2025
** Untitled (Workspace)
** File description:
** Ray
*/

#pragma once
#include "Include.hpp"
#include "Point3D.hpp"
#include "Vector3D.hpp"

namespace RayTracer {
    class Ray {
        public:
            Ray();
            Ray(math::Point3D origin, math::Vector3D direction);
            ~Ray();
            math::Point3D origin;
            math::Vector3D direction;
        protected:
        private:
    };    
}
