/*
** EPITECH PROJECT, 2025
** Untitled (Workspace)
** File description:
** Cylinder
*/

#pragma once
#include "Sphere.hpp"

namespace RayTracer {
    class Cylinder : public AForms
    {
        public:
            Cylinder(math::Point3D center, double radius, double height);
            ~Cylinder();
            bool hits(RayTracer::Ray ray) override;
            bool hitsVerif(RayTracer::Ray ray) override;
            math::Vector3D getIncidence() override;
            math::Point3D getPosition() override;

        protected:
        private:
            math::Point3D _center;
            double _height;
            double _radius;
    };
}