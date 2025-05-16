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
    this->_axis = axis.normalize();
    this->_radius = radius;
    this->_height = height;
    this->_normal = math::Vector3D(0, 1, 0);
}

RayTracer::Cylinder::~Cylinder()
{
}

bool RayTracer::Cylinder::intersectCylinder(const RayTracer::Ray &ray,
    double &t_min, math::Vector3D &normal) const
{
    const double EPSILON = 1e-6;

    math::Vector3D oc(ray.origin.x - _center.x, ray.origin.y - _center.y,
        ray.origin.z - _center.z);

    double dot_dir_axis = ray.direction.dot(_axis);
    double dot_oc_axis = oc.dot(_axis);

    double t_caps = -1.0;
    math::Vector3D caps_normal;
    bool hit_caps = false;

    if (std::fabs(dot_dir_axis) > EPSILON) {
        double t_bottom = -dot_oc_axis / dot_dir_axis;

        if (t_bottom > EPSILON) {
            math::Point3D hit_point(ray.origin.x + ray.direction.x * t_bottom,
                ray.origin.y + ray.direction.y * t_bottom,
                ray.origin.z + ray.direction.z * t_bottom);

            double dx = hit_point.x - _center.x;
            double dy = hit_point.y - _center.y;
            double dz = hit_point.z - _center.z;

            double dist_squared = dx * dx + dy * dy + dz * dz
                - (dot_oc_axis + t_bottom * dot_dir_axis)
                    * (dot_oc_axis + t_bottom * dot_dir_axis);

            if (dist_squared <= _radius * _radius + EPSILON) {
                t_caps = t_bottom;
                hit_caps = true;
                caps_normal = _axis * -1.0;
            }
        }

        double t_top = (_height - dot_oc_axis) / dot_dir_axis;

        if (t_top > EPSILON && (!hit_caps || t_top < t_caps)) {
            math::Point3D hit_point(ray.origin.x + ray.direction.x * t_top,
                ray.origin.y + ray.direction.y * t_top,
                ray.origin.z + ray.direction.z * t_top);

            math::Point3D top_center(_center.x + _axis.x * _height,
                _center.y + _axis.y * _height, _center.z + _axis.z * _height);

            double dx = hit_point.x - top_center.x;
            double dy = hit_point.y - top_center.y;
            double dz = hit_point.z - top_center.z;

            double dist_squared = dx * dx + dy * dy + dz * dz;

            if (dist_squared <= _radius * _radius + EPSILON) {
                t_caps = t_top;
                hit_caps = true;
                caps_normal = _axis;
            }
        }
    }

    math::Vector3D dir_perp = ray.direction - _axis * dot_dir_axis;
    math::Vector3D oc_perp = oc - _axis * dot_oc_axis;

    double a = dir_perp.dot(dir_perp);

    if (a < EPSILON)
        return hit_caps && t_caps > 0;

    double b = 2.0 * oc_perp.dot(dir_perp);
    double c = oc_perp.dot(oc_perp) - _radius * _radius;

    double discriminant = b * b - 4 * a * c;

    if (discriminant < 0)
        return hit_caps && t_caps > 0;

    double sqrtd = sqrt(discriminant);
    double t1 = (-b - sqrtd) / (2.0 * a);
    double t2 = (-b + sqrtd) / (2.0 * a);

    if (t1 > t2) {
        double temp = t1;
        t1 = t2;
        t2 = temp;
    }

    double t_side = -1.0;
    bool hit_side = false;

    if (t1 > EPSILON) {
        math::Point3D hit_point(ray.origin.x + ray.direction.x * t1,
            ray.origin.y + ray.direction.y * t1,
            ray.origin.z + ray.direction.z * t1);

        math::Vector3D hit_vec(hit_point.x - _center.x,
            hit_point.y - _center.y, hit_point.z - _center.z);

        double height_along_axis = hit_vec.dot(_axis);

        if (height_along_axis >= 0 && height_along_axis <= _height) {
            t_side = t1;
            hit_side = true;
        }
    }

    if (!hit_side && t2 > EPSILON) {
        math::Point3D hit_point(ray.origin.x + ray.direction.x * t2,
            ray.origin.y + ray.direction.y * t2,
            ray.origin.z + ray.direction.z * t2);

        math::Vector3D hit_vec(hit_point.x - _center.x,
            hit_point.y - _center.y, hit_point.z - _center.z);

        double height_along_axis = hit_vec.dot(_axis);

        if (height_along_axis >= 0 && height_along_axis <= _height) {
            t_side = t2;
            hit_side = true;
        }
    }

    if (!hit_side && !hit_caps)
        return false;

    if (hit_side && hit_caps) {
        if (t_caps < t_side) {
            t_min = t_caps;
            normal = caps_normal;
        } else {
            t_min = t_side;

            math::Point3D hit_point(ray.origin.x + ray.direction.x * t_side,
                ray.origin.y + ray.direction.y * t_side,
                ray.origin.z + ray.direction.z * t_side);

            math::Vector3D hit_vec(hit_point.x - _center.x,
                hit_point.y - _center.y, hit_point.z - _center.z);

            double height_along_axis = hit_vec.dot(_axis);

            math::Point3D axis_point(_center.x + _axis.x * height_along_axis,
                _center.y + _axis.y * height_along_axis,
                _center.z + _axis.z * height_along_axis);

            normal.x = hit_point.x - axis_point.x;
            normal.y = hit_point.y - axis_point.y;
            normal.z = hit_point.z - axis_point.z;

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

        math::Point3D hit_point(ray.origin.x + ray.direction.x * t_side,
            ray.origin.y + ray.direction.y * t_side,
            ray.origin.z + ray.direction.z * t_side);

        math::Vector3D hit_vec(hit_point.x - _center.x,
            hit_point.y - _center.y, hit_point.z - _center.z);

        double height_along_axis = hit_vec.dot(_axis);

        math::Point3D axis_point(_center.x + _axis.x * height_along_axis,
            _center.y + _axis.y * height_along_axis,
            _center.z + _axis.z * height_along_axis);

        normal.x = hit_point.x - axis_point.x;
        normal.y = hit_point.y - axis_point.y;
        normal.z = hit_point.z - axis_point.z;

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
        intersection.x = ray.origin.x + ray.direction.x * t_min;
        intersection.y = ray.origin.y + ray.direction.y * t_min;
        intersection.z = ray.origin.z + ray.direction.z * t_min;
        intersection.col = color;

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
