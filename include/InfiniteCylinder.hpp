/*
** EPITECH PROJECT, 2025
** B-OOP-400-LYN-4-1-raytracer-ulysse.couchoud
** File description:
** InfiniteCylinder
*/

#ifndef INFINITE_CYLINDER_HPP_
#define INFINITE_CYLINDER_HPP_

#include "AForms.hpp"
#include "Point3D.hpp"
#include "Ray.hpp"
#include "Vector3D.hpp"

namespace RayTracer {
class InfiniteCylinder : public AForms {
public:
    InfiniteCylinder(math::Point3D center, math::Vector3D axis, double radius);
    ~InfiniteCylinder();

    bool hits(RayTracer::Ray ray) override;
    bool hitsVerif(RayTracer::Ray ray) override;
    math::Vector3D getIncidence() override;
    math::Point3D getPosition() override;

private:
    math::Point3D _center;   // Point sur l'axe du cylindre
    math::Vector3D _axis;    // Axe du cylindre (normalisé)
    double _radius;          // Rayon du cylindre
    math::Vector3D _normal;  // Normale au point d'intersection

    // Méthode auxiliaire
    bool intersectInfiniteCylinder(const RayTracer::Ray &ray, double &t_min, math::Vector3D &normal) const;
};
}// namespace RayTracer

#endif /* !INFINITE_CYLINDER_HPP_ */