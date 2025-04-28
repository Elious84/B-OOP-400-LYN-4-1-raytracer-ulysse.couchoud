/*
** EPITECH PROJECT, 2025
** Untitled (Workspace)
** File description:
** Sphere
*/

#pragma once
#include "Include.hpp"
#include "Point3D.hpp"
#include "Vector3D.hpp"
#include "Ray.hpp"

namespace RayTracer {
    class Sphere {
        public:
            Sphere(math::Point3D center, double radius);
            ~Sphere();
            bool hits(RayTracer::Ray ray, math::Point3D &intersection);
        protected:
        private:
            math::Point3D _center;
            double _radius;

    };
}

