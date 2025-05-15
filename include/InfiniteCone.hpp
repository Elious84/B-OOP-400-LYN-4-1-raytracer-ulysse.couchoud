/*
** EPITECH PROJECT, 2025
** B-OOP-400-LYN-4-1-raytracer-ulysse.couchoud
** File description:
** InfiniteCone
*/

#ifndef INFINITE_CONE_HPP_
#define INFINITE_CONE_HPP_

#include "AForms.hpp"
#include "Ray.hpp"
#include "Vector3D.hpp"
#include "Point3D.hpp"

namespace RayTracer {
    class InfiniteCone : public AForms {
        public:
            InfiniteCone(math::Point3D apex, math::Vector3D axis, double angle);
            ~InfiniteCone() = default;

            bool hits(RayTracer::Ray ray) override;
            bool hitsVerif(RayTracer::Ray ray) override;
            math::Vector3D getIncidence() override;
            math::Point3D getPosition() override;

        private:
            math::Point3D _apex;
            math::Vector3D _axis;
            double _angle;
            double _cosSquaredAngle;
            bool _hitPositiveCone; // Pour savoir quel cône a été touché (positif ou négatif)
    };
}

#endif /* !INFINITE_CONE_HPP_ */