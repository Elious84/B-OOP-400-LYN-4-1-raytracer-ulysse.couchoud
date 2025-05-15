/*
** EPITECH PROJECT, 2025
** B-OOP-400-LYN-4-1-raytracer-ulysse.couchoud
** File description:
** InfiniteCylinder - Cylinder that extends infinitely along its axis
*/

#include "../include/InfiniteCylinder.hpp"
#include <cmath>

RayTracer::InfiniteCylinder::InfiniteCylinder(math::Point3D center,
    math::Vector3D axis, double radius)
{
    this->_center = center;
    this->_axis = axis.normalize();
    this->_radius = radius;
    this->_normal = math::Vector3D(0, 1, 0);
}

RayTracer::InfiniteCylinder::~InfiniteCylinder()
{
}

bool RayTracer::InfiniteCylinder::intersectInfiniteCylinder(
    const RayTracer::Ray &ray, double &t_min, math::Vector3D &normal) const
{
    const double EPSILON = 1e-6;

    math::Vector3D oc(ray.origin.x - _center.x, ray.origin.y - _center.y,
        ray.origin.z - _center.z);

    double dot_dir_axis = ray.direction.dot(_axis);
    double dot_oc_axis = oc.dot(_axis);

    math::Vector3D dir_perp = ray.direction - _axis * dot_dir_axis;
    math::Vector3D oc_perp = oc - _axis * dot_oc_axis;

    double a = dir_perp.dot(dir_perp);

    if (a < EPSILON)
        return false;

    double b = 2.0 * oc_perp.dot(dir_perp);
    double c = oc_perp.dot(oc_perp) - _radius * _radius;

    double discriminant = b * b - 4 * a * c;

    if (discriminant < 0)
        return false;

    double sqrtd = sqrt(discriminant);
    double t1 = (-b - sqrtd) / (2.0 * a);
    double t2 = (-b + sqrtd) / (2.0 * a);

    if (t1 > t2) {
        double temp = t1;
        t1 = t2;
        t2 = temp;
    }

    double t = -1.0;

    if (t1 > EPSILON) {
        t = t1;
    } else if (t2 > EPSILON) {
        t = t2;
    } else {
        return false;
    }

    math::Point3D hit_point(ray.origin.x + ray.direction.x * t,
        ray.origin.y + ray.direction.y * t,
        ray.origin.z + ray.direction.z * t);

    math::Vector3D hit_vec(hit_point.x - _center.x, hit_point.y - _center.y,
        hit_point.z - _center.z);

    double height_along_axis = hit_vec.dot(_axis);

    math::Point3D axis_point(_center.x + _axis.x * height_along_axis,
        _center.y + _axis.y * height_along_axis,
        _center.z + _axis.z * height_along_axis);

    normal.x = hit_point.x - axis_point.x;
    normal.y = hit_point.y - axis_point.y;
    normal.z = hit_point.z - axis_point.z;

    double length =
        sqrt(normal.x * normal.x + normal.y * normal.y + normal.z * normal.z);
    if (length > EPSILON) {
        normal.x /= length;
        normal.y /= length;
        normal.z /= length;
    }

    t_min = t;
    return true;
}

bool RayTracer::InfiniteCylinder::hits(RayTracer::Ray ray)
{
    double t_min;
    math::Vector3D normal;

    if (intersectInfiniteCylinder(ray, t_min, normal)) {
        intersection.x = ray.origin.x + ray.direction.x * t_min;
        intersection.y = ray.origin.y + ray.direction.y * t_min;
        intersection.z = ray.origin.z + ray.direction.z * t_min;
        intersection.col = color;

        _normal = normal;

        return true;
    }

    return false;
}

bool RayTracer::InfiniteCylinder::hitsVerif(RayTracer::Ray ray)
{
    double t_min;
    math::Vector3D normal;

    return intersectInfiniteCylinder(ray, t_min, normal);
}

math::Vector3D RayTracer::InfiniteCylinder::getIncidence()
{
    return _normal;
}

math::Point3D RayTracer::InfiniteCylinder::getPosition()
{
    return _center;
}
