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
    // Variables pour stocker les intersections possibles
    double t_cone = -1;
    double t_base = -1;
    math::Point3D baseHitPoint;
    
    // Test d'intersection avec la surface latérale du cône
    math::Vector3D oc = ray.origin - _apex;
    double a = ray.direction.dot(ray.direction) * _cosSquaredAngle
        - pow(ray.direction.dot(_axis), 2);
    double b = 2.0
        * (_cosSquaredAngle * oc.dot(ray.direction)
            - ray.direction.dot(_axis) * oc.dot(_axis));
    double c = _cosSquaredAngle * oc.dot(oc) - pow(oc.dot(_axis), 2);
    double discriminant = b * b - 4 * a * c;

    if (discriminant >= 0) {
        double t1 = (-b - sqrt(discriminant)) / (2 * a);
        double t2 = (-b + sqrt(discriminant)) / (2 * a);

        if (t1 > 0) {
            math::Point3D p = ray.origin + ray.direction * t1;
            math::Vector3D v = p - _apex;
            double h = v.dot(_axis);
            if (h >= 0 && h <= _height) {
                t_cone = t1;
            }
        }

        if (t2 > 0 && (t_cone < 0 || t2 < t_cone)) {
            math::Point3D p = ray.origin + ray.direction * t2;
            math::Vector3D v = p - _apex;
            double h = v.dot(_axis);
            if (h >= 0 && h <= _height) {
                t_cone = t2;
            }
        }
    }
    
    // Test d'intersection avec la base circulaire du cône
    math::Point3D baseCenter = _apex + _axis * _height;
    double baseRadius = _height * tan(_angle);
    math::Vector3D baseNormal = _axis * (-1.0);
    double denomBase = ray.direction.dot(baseNormal);
    
    if (fabs(denomBase) > 1e-6) {
        t_base = (baseCenter - ray.origin).dot(baseNormal) / denomBase;
        if (t_base > 0) {
            baseHitPoint = ray.origin + ray.direction * t_base;
            math::Vector3D baseToPoint = baseHitPoint - baseCenter;
            // Vérifier si le point est à l'intérieur du cercle de la base
            if (baseToPoint.length() > baseRadius) {
                t_base = -1; // Pas d'intersection avec la base
            }
        } else {
            t_base = -1; // Pas d'intersection avec la base (t négatif)
        }
    }
    
    // Déterminer quelle intersection est la plus proche
    if (t_cone > 0 && (t_base < 0 || t_cone < t_base)) {
        // L'intersection avec le cône est la plus proche
        intersection = ray.origin + ray.direction * t_cone;
        intersection.col = color;
        return true;
    } else if (t_base > 0) {
        // L'intersection avec la base est la plus proche
        intersection = baseHitPoint;
        intersection.col = color;
        return true;
    }
    
    return false;
}

bool RayTracer::Cone::hitsVerif(RayTracer::Ray ray)
{
    // Variables pour stocker les intersections possibles
    double t_cone = -1;
    double t_base = -1;
    
    // Test d'intersection avec la surface latérale du cône
    math::Vector3D oc = ray.origin - _apex;
    double a = ray.direction.dot(ray.direction) * _cosSquaredAngle
        - pow(ray.direction.dot(_axis), 2);
    double b = 2.0
        * (_cosSquaredAngle * oc.dot(ray.direction)
            - ray.direction.dot(_axis) * oc.dot(_axis));
    double c = _cosSquaredAngle * oc.dot(oc) - pow(oc.dot(_axis), 2);
    double discriminant = b * b - 4 * a * c;
    
    if (discriminant >= 0) {
        double t1 = (-b - sqrt(discriminant)) / (2 * a);
        double t2 = (-b + sqrt(discriminant)) / (2 * a);
        
        if (t1 > 0) {
            math::Point3D p = ray.origin + ray.direction * t1;
            math::Vector3D v = p - _apex;
            double h = v.dot(_axis);
            if (h >= 0 && h <= _height) {
                t_cone = t1;
            }
        }

        if (t2 > 0 && (t_cone < 0 || t2 < t_cone)) {
            math::Point3D p = ray.origin + ray.direction * t2;
            math::Vector3D v = p - _apex;
            double h = v.dot(_axis);
            if (h >= 0 && h <= _height) {
                t_cone = t2;
            }
        }
    }
    
    // Test d'intersection avec la base circulaire du cône
    math::Point3D baseCenter = _apex + _axis * _height;
    double baseRadius = _height * tan(_angle);
    math::Vector3D baseNormal = _axis * (-1.0);
    double denomBase = ray.direction.dot(baseNormal);
    
    if (fabs(denomBase) > 1e-6) {
        t_base = (baseCenter - ray.origin).dot(baseNormal) / denomBase;
        if (t_base > 0) {
            math::Point3D baseHitPoint = ray.origin + ray.direction * t_base;
            math::Vector3D baseToPoint = baseHitPoint - baseCenter;
            // Vérifier si le point est à l'intérieur du cercle de la base
            if (baseToPoint.length() > baseRadius) {
                t_base = -1; // Pas d'intersection avec la base
            }
        } else {
            t_base = -1; // Pas d'intersection avec la base (t négatif)
        }
    }
    
    // Il y a une intersection si au moins l'une des deux valeurs est positive
    return (t_cone > 0 || t_base > 0);
}

math::Vector3D RayTracer::Cone::getIncidence()
{
    math::Point3D baseCenter = _apex + _axis * _height;
    double distanceToBase = (intersection - baseCenter).dot(_axis);
    double epsilon = 0.00001; // Seuil pour détecter si on est sur la base

    if (fabs(distanceToBase) < epsilon) {
        // Point d'intersection sur la base du cône
        return _axis * (-1.0);
    } else {
        // Point d'intersection sur la surface latérale du cône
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