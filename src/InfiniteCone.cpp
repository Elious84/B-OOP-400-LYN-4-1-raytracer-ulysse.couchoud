/*
** EPITECH PROJECT, 2025
** B-OOP-400-LYN-4-1-raytracer-ulysse.couchoud
** File description:
** InfiniteCone
*/

#include "../include/InfiniteCone.hpp"
#include <cmath>
#include <iostream>

RayTracer::InfiniteCone::InfiniteCone(math::Point3D apex, math::Vector3D axis,
    double angle)
{
    this->_apex = apex;
    this->_axis = axis.normalize();
    this->_angle = angle * M_PI / 180.0;// Convertir en radians
    this->_cosSquaredAngle = cos(this->_angle) * cos(this->_angle);
    this->_hitPositiveCone = true;// Valeur par défaut
}

bool RayTracer::InfiniteCone::hits(RayTracer::Ray ray)
{
    math::Vector3D oc = ray.origin - _apex;

    double a = ray.direction.dot(ray.direction) * _cosSquaredAngle
        - pow(ray.direction.dot(_axis), 2);
    double b = 2.0
        * (_cosSquaredAngle * oc.dot(ray.direction)
            - ray.direction.dot(_axis) * oc.dot(_axis));
    double c = _cosSquaredAngle * oc.dot(oc) - pow(oc.dot(_axis), 2);

    double discriminant = b * b - 4 * a * c;

    if (discriminant < 0) {
        return false;
    }

    double t1 = (-b - sqrt(discriminant)) / (2 * a);
    double t2 = (-b + sqrt(discriminant)) / (2 * a);

    double t = -1;
    bool positiveHit = false;

    if (t1 > 0) {
        math::Point3D p = ray.origin + ray.direction * t1;
        math::Vector3D v = p - _apex;
        double dotProduct = v.dot(_axis);
        if (dotProduct
            != 0) {
            t = t1;
            positiveHit = (dotProduct > 0);
        }
    }

    if (t2 > 0 && (t < 0 || t2 < t)) {
        math::Point3D p = ray.origin + ray.direction * t2;
        math::Vector3D v = p - _apex;
        double dotProduct = v.dot(_axis);
        if (dotProduct != 0) {
            t = t2;
            positiveHit = (dotProduct > 0);
        }
    }
    if (t > 0) {
        _hitPositiveCone = positiveHit;
        intersection = ray.origin + ray.direction * t;
        intersection.col = color;
        return true;
    }

    return false;
}

bool RayTracer::InfiniteCone::hitsVerif(RayTracer::Ray ray)
{
    math::Vector3D oc = ray.origin - _apex;
    double a = ray.direction.dot(ray.direction) * _cosSquaredAngle
        - pow(ray.direction.dot(_axis), 2);
    double b = 2.0
        * (_cosSquaredAngle * oc.dot(ray.direction)
            - ray.direction.dot(_axis) * oc.dot(_axis));
    double c = _cosSquaredAngle * oc.dot(oc) - pow(oc.dot(_axis), 2);

    double discriminant = b * b - 4 * a * c;

    if (discriminant < 0) {
        return false;
    }

    double t1 = (-b - sqrt(discriminant)) / (2 * a);
    double t2 = (-b + sqrt(discriminant)) / (2 * a);
    if (t1 > 0 || t2 > 0) {
        return true;
    }

    return false;
}

math::Vector3D RayTracer::InfiniteCone::getIncidence()
{
    double h = (intersection - _apex).dot(_axis);
    math::Point3D projectionPoint = _apex + (_axis * h);
    math::Vector3D normal = intersection - projectionPoint;

    if (!_hitPositiveCone) {
        normal = normal * (-1.0);
    }

    return normal.normalize();
}

math::Point3D RayTracer::InfiniteCone::getPosition()
{
    return _apex;
}
