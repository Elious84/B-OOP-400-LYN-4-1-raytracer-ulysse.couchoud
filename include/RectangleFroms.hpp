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

namespace RayTracer {
class RectangleFroms : public AForms {
public:
    RectangleFroms(math::Point3D center, math::Vector3D size,
        math::Vector3D rotation);
    ~RectangleFroms();

    bool hits(RayTracer::Ray ray) override;
    bool hitsVerif(RayTracer::Ray ray) override;
    math::Vector3D getIncidence() override;
    math::Point3D getPosition() override;

private:
    math::Point3D _center;   // Centre du rectangle
    math::Vector3D _size;    // Dimensions (largeur, hauteur, profondeur)
    math::Vector3D _rotation;// Rotation en degrés (x, y, z)
    math::Vector3D _normal;  // Stocke la normale du dernier hit

    // Matrices de rotation
    double _rotationMatrix[3][3];
    double _invRotationMatrix[3][3];

    // Méthodes auxiliaires
    void computeRotationMatrix();
    math::Vector3D applyRotation(const math::Vector3D &v) const;
    math::Vector3D applyInverseRotation(const math::Vector3D &v) const;
    bool intersectAABB(const RayTracer::Ray &ray, double &t_min,
        math::Vector3D &normal) const;
};
}// namespace RayTracer

#endif /* !RECTANGLEFORMS_HPP_ */
