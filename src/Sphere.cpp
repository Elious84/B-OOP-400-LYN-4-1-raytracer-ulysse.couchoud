/*
** EPITECH PROJECT, 2025
** Untitled (Workspace)
** File description:
** Sphere
*/

#include "../include/Sphere.hpp"

RayTracer::Sphere::Sphere(math::Point3D center, double radius)
{
    this->_center = center;
    this->_radius = radius;
}

RayTracer::Sphere::~Sphere()
{
}

bool RayTracer::Sphere::hits(RayTracer::Ray ray, math::Point3D &intersection)
{
    math::Vector3D oc = ray.origin - _center;

    double a = ray.direction.dot(ray.direction);
    double b = 2.0 * oc.dot(ray.direction);
    double c = oc.dot(oc) - (_radius * _radius);
    double discriminant = b * b - 4 * a * c;

    if (discriminant < 0)
        return false;
    else {
        double t1 = (-b - sqrt(discriminant) / 2 * a);
        double t2 = (-b + sqrt(discriminant) / 2 * a);
        double t = (t1 > 0) ? t1 : t2;
        intersection = (ray.origin + t) * ray.direction;
        //math::Vector3D inci = intersection - _center;
        //double scalaire = ray.direction.dot(inci);
        //double norme_inci = sqrt(inci.x * inci.x + inci.y * inci.y + inci.z * inci.z);
        //double norme_ray = sqrt(ray.direction.x * ray.direction.x + ray.direction.y * ray.direction.y + ray.direction.z * ray.direction.z);
        //double angle = acos(scalaire / norme_inci * norme_ray);
        //intersection.col.r = 255 - angle;
        //intersection.col.g = 255 - angle;
        //intersection.col.b = 255 - angle;
        return true;
    }
}
