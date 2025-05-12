/*
** EPITECH PROJECT, 2025
** B-OOP-400-LYN-4-1-raytracer-ulysse.couchoud
** File description:
** Cone
*/

#include "../include/Cone.hpp"
#include <bits/algorithmfwd.h>
#include <cmath>
#include <cstdlib>
#include <iostream>

RayTracer::Cone::Cone(math::Point3D apex, math::Vector3D axis, double angle,
    double height)
{
    this->_apex = apex;
    this->_axis = axis.normalize();
    this->_angle = angle * M_PI / 180.0;// Convertir en radians
    this->_cosSquaredAngle = cos(this->_angle) * cos(this->_angle);
    this->_height = height;
}

RayTracer::Cone::~Cone()
{
}

bool RayTracer::Cone::hits(RayTracer::Ray ray)
{
    double distToApex = (ray.origin - _apex).length();
    double epsilon = 0.00001;// Très petit seuil

    if (distToApex < epsilon) {
        intersection = _apex;
        intersection.col = color;
        return true;
    }

    math::Vector3D toApex = _apex - ray.origin;
    double lengthToApex = toApex.length();
    math::Vector3D normalizedToApex = toApex / lengthToApex;

    if ((normalizedToApex - ray.direction.normalize()).length() < epsilon) {
        intersection = _apex;
        intersection.col = color;
        return true;
    }

    // Test d'intersection avec la base circulaire du cône
    math::Point3D baseCenter = _apex + _axis * _height;
    double baseRadius = _height * tan(_angle);
    math::Vector3D baseNormal = _axis * (-1.0);
    double denomBase = ray.direction.dot(baseNormal);
    if (fabs(denomBase) > 1e-6) {
        double t_base = (baseCenter - ray.origin).dot(baseNormal) / denomBase;
        if (t_base > 0) {
            math::Point3D baseHitPoint = ray.origin + ray.direction * t_base;
            math::Vector3D baseToPoint = baseHitPoint - baseCenter;
            if (baseToPoint.length() <= baseRadius) {
                intersection = baseHitPoint;
                intersection.col = color;
                return true;
            }
        }
    }
    math::Vector3D oc = ray.origin - _apex;

    double a = ray.direction.dot(ray.direction) * _cosSquaredAngle
        - pow(ray.direction.dot(_axis), 2);
    double b = 2.0
        * (_cosSquaredAngle * oc.dot(ray.direction)
            - ray.direction.dot(_axis) * oc.dot(_axis));
    double c = _cosSquaredAngle * oc.dot(oc) - pow(oc.dot(_axis), 2);

    double discriminant = b * b - 4 * a * c;

    if (discriminant < 0)
        return false;
    double t1 = (-b - sqrt(discriminant)) / (2 * a);
    double t2 = (-b + sqrt(discriminant)) / (2 * a);
    double t = -1;

    if (t1 > 0) {
        math::Point3D p = ray.origin + ray.direction * t1;
        math::Vector3D v = p - _apex;
        double h = v.dot(_axis);
        if (h >= 0
            && h <= _height) {
            t = t1;
        }
    }

    if (t2 > 0 && (t < 0 || t2 < t)) {
        math::Point3D p = ray.origin + ray.direction * t2;
        math::Vector3D v = p - _apex;
        double h = v.dot(_axis);
        if (h >= 0
            && h <= _height) {
            t = t2;
        }
    }
    if (t > 0) {
        math::Point3D hitPoint = ray.origin + ray.direction * t;
        if ((hitPoint - _apex).length() < epsilon) {
            intersection = _apex;
        } else {
            intersection = hitPoint;
        }

        intersection.col = color;
        return true;
    }

    return false;
}

bool RayTracer::Cone::hitsVerif(RayTracer::Ray ray)
{
    double distToApex = (ray.origin - _apex).length();
    double epsilon = 0.00001;// Très petit seuil
    if (distToApex < epsilon) {
        return true;
    }
    math::Vector3D toApex = _apex - ray.origin;
    double lengthToApex = toApex.length();
    math::Vector3D normalizedToApex = toApex / lengthToApex;
    if ((normalizedToApex - ray.direction.normalize()).length() < epsilon) {
        return true;
    }
    math::Point3D baseCenter = _apex + _axis * _height;
    double baseRadius = _height * tan(_angle);
    math::Vector3D baseNormal = _axis * (-1.0);
    double denomBase = ray.direction.dot(baseNormal);
    if (fabs(denomBase) > 1e-6) {
        double t_base = (baseCenter - ray.origin).dot(baseNormal) / denomBase;
        if (t_base > 0) {
            math::Point3D baseHitPoint = ray.origin + ray.direction * t_base;
            math::Vector3D baseToPoint = baseHitPoint - baseCenter;
            if (baseToPoint.length() <= baseRadius) {
                return true;
            }
        }
    }
    math::Vector3D oc = ray.origin - _apex;
    double a = ray.direction.dot(ray.direction) * _cosSquaredAngle
        - pow(ray.direction.dot(_axis), 2);
    double b = 2.0
        * (_cosSquaredAngle * oc.dot(ray.direction)
            - ray.direction.dot(_axis) * oc.dot(_axis));
    double c = _cosSquaredAngle * oc.dot(oc) - pow(oc.dot(_axis), 2);
    double discriminant = b * b - 4 * a * c;
    if (discriminant < 0)
        return false;
    double t1 = (-b - sqrt(discriminant)) / (2 * a);
    double t2 = (-b + sqrt(discriminant)) / (2 * a);
    if (t1 > 0) {
        math::Point3D p = ray.origin + ray.direction * t1;
        math::Vector3D v = p - _apex;
        double h = v.dot(_axis);
        if (h >= 0 && h <= _height) {
            return true;
        }
    }

    if (t2 > 0) {
        math::Point3D p = ray.origin + ray.direction * t2;
        math::Vector3D v = p - _apex;
        double h = v.dot(_axis);
        if (h >= 0 && h <= _height) {
            return true;
        }
    }

    return false;
}

math::Vector3D RayTracer::Cone::getIncidence()
{
    double epsilon = 0.00001;// Très petit seuil
    if ((intersection - _apex).length() < epsilon) {
        return _axis * (-1.0);
    }
    math::Point3D baseCenter = _apex + _axis * _height;
    double distanceToBase = (intersection - baseCenter).dot(_axis);

    if (fabs(distanceToBase) < epsilon) {
        return _axis * (-1.0);
    } else {
        double h = (intersection - _apex).dot(_axis);
        math::Point3D projectionPoint = _apex + (_axis * h);
        math::Vector3D normal = intersection - projectionPoint;
        return normal.normalize();
    }
}

void RayTracer::Cone::setHeight(double height)
{
    _height = height;
}

double RayTracer::Cone::getHeight() const
{
    return _height;
}

math::Point3D RayTracer::Cone::getPosition()
{
    return _apex;
}
