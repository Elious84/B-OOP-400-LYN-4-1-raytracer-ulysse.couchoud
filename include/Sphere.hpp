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
#include "AForms.hpp"

namespace RayTracer {
    class Sphere : public AForms
    {
        public:
            Sphere(math::Point3D center, double radius);
            ~Sphere();
            bool hits(RayTracer::Ray ray) override;
            bool hitsVerif(RayTracer::Ray ray) override;
            math::Vector3D getIncidence() override;
            math::Point3D getCenter();
            math::Point3D getPosition() override;
        protected:
        private:
            math::Point3D _center;
            double _radius;
    };
}

