/*
** EPITECH PROJECT, 2025
** Untitled (Workspace)
** File description:
** Plane
*/

#pragma once
#include "Sphere.hpp"

namespace RayTracer {
    class Plane : public AForms {
        public:
            Plane(math::Point3D center, double radius);
            ~Plane();
            bool hits(RayTracer::Ray ray) override;
            bool hitsVerif(RayTracer::Ray ray) override;
            math::Vector3D getIncidence() override;
        protected:
        private:
            math::Point3D _center;
            double _radius;
    };
}