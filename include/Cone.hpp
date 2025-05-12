/*
** EPITECH PROJECT, 2025
** B-OOP-400-LYN-4-1-raytracer-ulysse.couchoud
** File description:
** Cone
*/

#ifndef CONE_HPP_
#define CONE_HPP_

#include "AForms.hpp"
#include "Ray.hpp"
#include "Vector3D.hpp"
#include "Point3D.hpp"

namespace RayTracer {
    class Cone : public AForms {
        public:
            Cone(math::Point3D apex, math::Vector3D axis, double angle, double height);
            ~Cone();

            bool hits(RayTracer::Ray ray) override;
            bool hitsVerif(RayTracer::Ray ray) override;
            math::Vector3D getIncidence() override;
            math::Point3D getPosition() override;
            void setHeight(double height);
            double getHeight() const;

        private:
            math::Point3D _apex;
            math::Vector3D _axis;
            double _angle;
            double _cosSquaredAngle;
            double _height;
    };
}

#endif /* !CONE_HPP_ */