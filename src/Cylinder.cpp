/*
** EPITECH PROJECT, 2025
** B-OOP-400-LYN-4-1-raytracer-ulysse.couchoud
** File description:
** Cylinder - Fixed lighting issues on cylinder caps
*/

#include "../include/Cylinder.hpp"
#include <cmath>

RayTracer::Cylinder::Cylinder(math::Point3D center, math::Vector3D axis,
    double radius, double height)
{
    this->_center = center;
    this->_axis = axis.normalize();// Normaliser l'axe
    this->_radius = radius;
    this->_height = height;
    this->_normal = math::Vector3D(0, 1, 0);// Normal default
}

RayTracer::Cylinder::~Cylinder()
{
}

bool RayTracer::Cylinder::intersectCylinder(const RayTracer::Ray &ray,
    double &t_min, math::Vector3D &normal) const
{
    // Epsilon pour les comparaisons avec 0
    const double EPSILON = 1e-6;

    // On obtient un vecteur du centre du cylindre vers l'origine du rayon
    math::Vector3D oc(ray.origin.x - _center.x, ray.origin.y - _center.y,
        ray.origin.z - _center.z);

    // Calculer les projections du rayon et du vecteur origine-centre sur l'axe du cylindre
    double dot_dir_axis = ray.direction.dot(_axis);
    double dot_oc_axis = oc.dot(_axis);

    // 1. D'abord, vérifier les intersections avec les bases du cylindre
    double t_caps = -1.0;
    math::Vector3D caps_normal;
    bool hit_caps = false;

    // Si le rayon n'est pas parallèle à l'axe
    if (std::fabs(dot_dir_axis) > EPSILON) {
        // Base inférieure (à la position du centre)
        double t_bottom = -dot_oc_axis / dot_dir_axis;

        if (t_bottom > EPSILON) {
            // Point d'intersection avec le plan de la base inférieure
            math::Point3D hit_point(ray.origin.x + ray.direction.x * t_bottom,
                ray.origin.y + ray.direction.y * t_bottom,
                ray.origin.z + ray.direction.z * t_bottom);

            // Calculer la distance du point d'intersection au centre de la base
            double dx = hit_point.x - _center.x;
            double dy = hit_point.y - _center.y;
            double dz = hit_point.z - _center.z;

            // Distance au carré pour éviter de calculer une racine carrée
            double dist_squared = dx * dx + dy * dy + dz * dz
                - (dot_oc_axis + t_bottom * dot_dir_axis)
                    * (dot_oc_axis + t_bottom * dot_dir_axis);

            if (dist_squared <= _radius * _radius + EPSILON) {
                t_caps = t_bottom;
                hit_caps = true;
                caps_normal = _axis * -1.0;// Vers l'extérieur
            }
        }

        // Base supérieure (à height le long de l'axe depuis le centre)
        double t_top = (_height - dot_oc_axis) / dot_dir_axis;

        if (t_top > EPSILON && (!hit_caps || t_top < t_caps)) {
            // Point d'intersection avec le plan de la base supérieure
            math::Point3D hit_point(ray.origin.x + ray.direction.x * t_top,
                ray.origin.y + ray.direction.y * t_top,
                ray.origin.z + ray.direction.z * t_top);

            // Centre de la base supérieure
            math::Point3D top_center(_center.x + _axis.x * _height,
                _center.y + _axis.y * _height, _center.z + _axis.z * _height);

            // Calculer la distance du point d'intersection au centre de la base supérieure
            double dx = hit_point.x - top_center.x;
            double dy = hit_point.y - top_center.y;
            double dz = hit_point.z - top_center.z;

            // Distance au carré
            double dist_squared = dx * dx + dy * dy + dz * dz;

            if (dist_squared <= _radius * _radius + EPSILON) {
                t_caps = t_top;
                hit_caps = true;
                caps_normal = _axis;// Vers l'extérieur
            }
        }
    }

    // 2. Ensuite, vérifier les intersections avec la surface latérale
    // Calculer les composantes perpendiculaires à l'axe
    math::Vector3D dir_perp = ray.direction - _axis * dot_dir_axis;
    math::Vector3D oc_perp = oc - _axis * dot_oc_axis;

    // Coefficients de l'équation quadratique
    double a = dir_perp.dot(dir_perp);

    // Si a est trop proche de zéro, le rayon est parallèle à la surface
    if (a < EPSILON)
        return hit_caps && t_caps > 0;

    double b = 2.0 * oc_perp.dot(dir_perp);
    double c = oc_perp.dot(oc_perp) - _radius * _radius;

    // Discriminant
    double discriminant = b * b - 4 * a * c;

    // Si le discriminant est négatif, pas d'intersection avec la surface latérale
    if (discriminant < 0)
        return hit_caps && t_caps > 0;

    // Calcul des racines
    double sqrtd = sqrt(discriminant);
    double t1 = (-b - sqrtd) / (2.0 * a);
    double t2 = (-b + sqrtd) / (2.0 * a);

    // Ordonner les racines
    if (t1 > t2) {
        double temp = t1;
        t1 = t2;
        t2 = temp;
    }

    // Trouver la première intersection valide
    double t_side = -1.0;
    bool hit_side = false;

    // Vérifier la première racine
    if (t1 > EPSILON) {
        // Point d'intersection
        math::Point3D hit_point(ray.origin.x + ray.direction.x * t1,
            ray.origin.y + ray.direction.y * t1,
            ray.origin.z + ray.direction.z * t1);

        // Vérifier si le point est entre les deux bases
        math::Vector3D hit_vec(hit_point.x - _center.x,
            hit_point.y - _center.y, hit_point.z - _center.z);

        double height_along_axis = hit_vec.dot(_axis);

        if (height_along_axis >= 0 && height_along_axis <= _height) {
            t_side = t1;
            hit_side = true;
        }
    }

    // Si la première racine n'est pas valide, vérifier la seconde
    if (!hit_side && t2 > EPSILON) {
        // Point d'intersection
        math::Point3D hit_point(ray.origin.x + ray.direction.x * t2,
            ray.origin.y + ray.direction.y * t2,
            ray.origin.z + ray.direction.z * t2);

        // Vérifier si le point est entre les deux bases
        math::Vector3D hit_vec(hit_point.x - _center.x,
            hit_point.y - _center.y, hit_point.z - _center.z);

        double height_along_axis = hit_vec.dot(_axis);

        if (height_along_axis >= 0 && height_along_axis <= _height) {
            t_side = t2;
            hit_side = true;
        }
    }

    // 3. Déterminer quelle intersection (base ou surface latérale) est la plus proche
    if (!hit_side && !hit_caps)
        return false;

    if (hit_side && hit_caps) {
        // Choisir l'intersection la plus proche
        if (t_caps < t_side) {
            t_min = t_caps;
            normal = caps_normal;
        } else {
            t_min = t_side;

            // Calculer la normale à la surface latérale
            math::Point3D hit_point(ray.origin.x + ray.direction.x * t_side,
                ray.origin.y + ray.direction.y * t_side,
                ray.origin.z + ray.direction.z * t_side);

            // Trouver le point sur l'axe correspondant à la hauteur du point d'intersection
            math::Vector3D hit_vec(hit_point.x - _center.x,
                hit_point.y - _center.y, hit_point.z - _center.z);

            double height_along_axis = hit_vec.dot(_axis);

            math::Point3D axis_point(_center.x + _axis.x * height_along_axis,
                _center.y + _axis.y * height_along_axis,
                _center.z + _axis.z * height_along_axis);

            // Normale = vecteur du point sur l'axe au point d'intersection
            normal.x = hit_point.x - axis_point.x;
            normal.y = hit_point.y - axis_point.y;
            normal.z = hit_point.z - axis_point.z;

            // Normaliser
            double length = sqrt(normal.x * normal.x + normal.y * normal.y
                + normal.z * normal.z);
            if (length > EPSILON) {
                normal.x /= length;
                normal.y /= length;
                normal.z /= length;
            }
        }
    } else if (hit_side) {
        t_min = t_side;

        // Calculer la normale à la surface latérale
        math::Point3D hit_point(ray.origin.x + ray.direction.x * t_side,
            ray.origin.y + ray.direction.y * t_side,
            ray.origin.z + ray.direction.z * t_side);

        // Trouver le point sur l'axe correspondant à la hauteur du point d'intersection
        math::Vector3D hit_vec(hit_point.x - _center.x,
            hit_point.y - _center.y, hit_point.z - _center.z);

        double height_along_axis = hit_vec.dot(_axis);

        math::Point3D axis_point(_center.x + _axis.x * height_along_axis,
            _center.y + _axis.y * height_along_axis,
            _center.z + _axis.z * height_along_axis);

        // Normale = vecteur du point sur l'axe au point d'intersection
        normal.x = hit_point.x - axis_point.x;
        normal.y = hit_point.y - axis_point.y;
        normal.z = hit_point.z - axis_point.z;

        // Normaliser
        double length = sqrt(
            normal.x * normal.x + normal.y * normal.y + normal.z * normal.z);
        if (length > EPSILON) {
            normal.x /= length;
            normal.y /= length;
            normal.z /= length;
        }
    } else {
        t_min = t_caps;
        normal = caps_normal;
    }

    return true;
}

bool RayTracer::Cylinder::hits(RayTracer::Ray ray)
{
    double t_min;
    math::Vector3D normal;

    if (intersectCylinder(ray, t_min, normal)) {
        // Calculer le point d'intersection
        intersection.x = ray.origin.x + ray.direction.x * t_min;
        intersection.y = ray.origin.y + ray.direction.y * t_min;
        intersection.z = ray.origin.z + ray.direction.z * t_min;
        intersection.col = color;

        // Stocker la normale pour les calculs d'éclairage
        _normal = normal;

        return true;
    }

    return false;
}

bool RayTracer::Cylinder::hitsVerif(RayTracer::Ray ray)
{
    double t_min;
    math::Vector3D normal;

    return intersectCylinder(ray, t_min, normal);
}

math::Vector3D RayTracer::Cylinder::getIncidence()
{
    return _normal;
}

math::Point3D RayTracer::Cylinder::getPosition()
{
    return _center;
}
