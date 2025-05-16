/*
** EPITECH PROJECT, 2025
** B-OOP-400-LYN-4-1-raytracer-ulysse.couchoud
** File description:
** RectangleFroms
*/

#ifndef RECTANGLEFORMS_HPP_
#define RECTANGLEFORMS_HPP_

#include "AForms.hpp"
#include "Point3D.hpp"
#include "Ray.hpp"
#include "Vector3D.hpp"

namespace RayTracer
{
    class RectangleFroms : public AForms
    {
        public:
            RectangleFroms(math::Point3D center, math::Vector3D size,
                math::Vector3D rotation);
            ~RectangleFroms();

            bool hits(RayTracer::Ray ray) override;
            bool hitsVerif(RayTracer::Ray ray) override;
            math::Vector3D getIncidence() override;
            math::Point3D getPosition() override;

        private:
            math::Point3D _center;
            math::Vector3D _size;
            math::Vector3D _rotation;
            math::Vector3D _normal;

            double _rotationMatrix[3][3];
            double _invRotationMatrix[3][3];

            void computeRotationMatrix();
            math::Vector3D applyRotation(const math::Vector3D &v) const;
            math::Vector3D applyInverseRotation(const math::Vector3D &v) const;
            bool intersectAABB(const RayTracer::Ray &ray, double &t_min,
                math::Vector3D &normal) const;
    };
}

#endif
