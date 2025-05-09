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
            Plane(double position, math::Vector3D normal);
            ~Plane();
            bool hits(RayTracer::Ray ray) override;
            bool hitsVerif(RayTracer::Ray ray) override;
            math::Vector3D getIncidence() override;
            math::Point3D getPosition() override;
        protected:
        private:
            double _position;
            math::Point3D _center;
            math::Vector3D _normal;
    };
}
