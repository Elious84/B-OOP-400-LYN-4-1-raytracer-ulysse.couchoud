/*
** EPITECH PROJECT, 2025
** B-OOP-400-LYN-4-1-raytracer-ulysse.couchoud
** File description:
** Cylinder
*/

#ifndef CYLINDER_HPP_
#define CYLINDER_HPP_

#include "AForms.hpp"
#include "Point3D.hpp"
#include "Ray.hpp"
#include "Vector3D.hpp"

namespace RayTracer
{
    class Cylinder : public AForms
    {
        public:
            Cylinder(math::Point3D center, math::Vector3D axis, double radius, double height);
            ~Cylinder();

            bool hits(RayTracer::Ray ray) override;
            bool hitsVerif(RayTracer::Ray ray) override;
            math::Vector3D getIncidence() override;
            math::Point3D getPosition() override;

        private:
            math::Point3D _center;
            math::Vector3D _axis;
            double _radius;
            double _height;
            math::Vector3D _normal;

            bool intersectCylinder(const RayTracer::Ray &ray, double &t_min, math::Vector3D &normal) const;
    };
}

#endif