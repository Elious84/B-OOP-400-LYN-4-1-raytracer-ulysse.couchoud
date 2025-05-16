/*
** EPITECH PROJECT, 2025
** B-OOP-400-LYN-4-1-raytracer-ulysse.couchoud
** File description:
** TriangularPrism
*/

#include "../include/TriangularPrism.hpp"
#include <cmath>

RayTracer::TriangularPrism::TriangularPrism(math::Point3D center, math::Vector3D size, math::Vector3D rotation)
{
    this->_center = center;
    this->_size = size;
    this->_rotation = rotation;
    this->_normal = math::Vector3D(0, 1, 0);
    computeRotationMatrix();
}

RayTracer::TriangularPrism::~TriangularPrism()
{
}

void RayTracer::TriangularPrism::computeRotationMatrix()
{
    double rx = _rotation.x * M_PI / 180.0;
    double ry = _rotation.y * M_PI / 180.0;
    double rz = _rotation.z * M_PI / 180.0;

    double rotX[3][3] = {
        {1, 0, 0},
        {0, cos(rx), -sin(rx)},
        {0, sin(rx), cos(rx)}
    };

    double rotY[3][3] = {
        {cos(ry), 0, sin(ry)},
        {0, 1, 0},
        {-sin(ry), 0, cos(ry)}
    };

    double rotZ[3][3] = {
        {cos(rz), -sin(rz), 0},
        {sin(rz), cos(rz), 0},
        {0, 0, 1}
    };

    double temp[3][3] = {0};
    double result[3][3] = {0};

    // Combine rotation matrices: rotX * rotY * rotZ
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            for (int k = 0; k < 3; k++) {
                temp[i][j] += rotZ[i][k] * rotY[k][j];
            }
        }
    }
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            for (int k = 0; k < 3; k++) {
                result[i][j] += temp[i][k] * rotX[k][j];
            }
        }
    }
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            _rotationMatrix[i][j] = result[i][j];
        }
    }
    // Compute inverse rotation matrix (transpose of rotation matrix)
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            _invRotationMatrix[i][j] = _rotationMatrix[j][i];
        }
    }
}

math::Vector3D RayTracer::TriangularPrism::applyRotation(const math::Vector3D& v) const
{
    math::Vector3D result;
    result.x = _rotationMatrix[0][0] * v.x + _rotationMatrix[0][1] * v.y + _rotationMatrix[0][2] * v.z;
    result.y = _rotationMatrix[1][0] * v.x + _rotationMatrix[1][1] * v.y + _rotationMatrix[1][2] * v.z;
    result.z = _rotationMatrix[2][0] * v.x + _rotationMatrix[2][1] * v.y + _rotationMatrix[2][2] * v.z;
    return result;
}

math::Vector3D RayTracer::TriangularPrism::applyInverseRotation(const math::Vector3D& v) const
{
    math::Vector3D result;
    result.x = _invRotationMatrix[0][0] * v.x + _invRotationMatrix[0][1] * v.y + _invRotationMatrix[0][2] * v.z;
    result.y = _invRotationMatrix[1][0] * v.x + _invRotationMatrix[1][1] * v.y + _invRotationMatrix[1][2] * v.z;
    result.z = _invRotationMatrix[2][0] * v.x + _invRotationMatrix[2][1] * v.y + _invRotationMatrix[2][2] * v.z;
    return result;
}

bool RayTracer::TriangularPrism::rayTriangleIntersect(const math::Point3D &v0, const math::Point3D &v1, 
    const math::Point3D &v2, const RayTracer::Ray &ray, double &t, double &u, double &v) const
{
    math::Vector3D v0v1(v1.x - v0.x, v1.y - v0.y, v1.z - v0.z);
    math::Vector3D v0v2(v2.x - v0.x, v2.y - v0.y, v2.z - v0.z);
    
    // Calcul du produit vectoriel manuellement au lieu d'utiliser cross
    math::Vector3D pvec(
        ray.direction.y * v0v2.z - ray.direction.z * v0v2.y,
        ray.direction.z * v0v2.x - ray.direction.x * v0v2.z,
        ray.direction.x * v0v2.y - ray.direction.y * v0v2.x
    );
    
    double det = v0v1.dot(pvec);
    
    // Si le déterminant est proche de zéro, le rayon est parallèle au triangle
    const double EPSILON = 1e-8;
    if (std::fabs(det) < EPSILON)
        return false;
    
    double invDet = 1.0 / det;
    
    math::Vector3D tvec(ray.origin.x - v0.x, ray.origin.y - v0.y, ray.origin.z - v0.z);
    u = tvec.dot(pvec) * invDet;
    if (u < 0 || u > 1)
        return false;
    
    // Calcul du produit vectoriel manuellement
    math::Vector3D qvec(
        tvec.y * v0v1.z - tvec.z * v0v1.y,
        tvec.z * v0v1.x - tvec.x * v0v1.z,
        tvec.x * v0v1.y - tvec.y * v0v1.x
    );
    
    v = ray.direction.dot(qvec) * invDet;
    if (v < 0 || u + v > 1)
        return false;
    
    t = v0v2.dot(qvec) * invDet;
    
    return (t > EPSILON);
}

bool RayTracer::TriangularPrism::intersectTriangularPrism(const RayTracer::Ray &ray, double &t_min,
    math::Vector3D &normal) const
{
    // Define the 6 vertices of the triangular prism in local coordinates
    // We'll define a prism centered at the origin with base on the xy plane
    double halfWidth = _size.x / 2;
    double halfHeight = _size.y / 2;
    double halfDepth = _size.z / 2;
    
    math::Point3D v0(_center.x - halfWidth, _center.y - halfHeight, _center.z - halfDepth);
    math::Point3D v1(_center.x + halfWidth, _center.y - halfHeight, _center.z - halfDepth);
    math::Point3D v2(_center.x, _center.y + halfHeight, _center.z - halfDepth);
    math::Point3D v3(_center.x - halfWidth, _center.y - halfHeight, _center.z + halfDepth);
    math::Point3D v4(_center.x + halfWidth, _center.y - halfHeight, _center.z + halfDepth);
    math::Point3D v5(_center.x, _center.y + halfHeight, _center.z + halfDepth);
    
    // Define the 5 faces of the triangular prism (2 triangular faces, 3 rectangular faces)
    // For each face, we'll store the hit distance and normal
    double t_face = INFINITY;
    math::Vector3D face_normal;
    double u, v;
    bool hit = false;
    
    // Triangle face 1 (base)
    if (rayTriangleIntersect(v0, v1, v2, ray, t_face, u, v) && t_face < t_min) {
        t_min = t_face;
        normal = math::Vector3D(0, 0, -1); // Facing back
        hit = true;
    }
    
    // Triangle face 2 (top)
    double t_tmp;
    if (rayTriangleIntersect(v3, v5, v4, ray, t_tmp, u, v) && t_tmp < t_min) {
        t_min = t_tmp;
        normal = math::Vector3D(0, 0, 1); // Facing front
        hit = true;
    }
    
    // Rectangular face 1 (bottom)
    if (rayTriangleIntersect(v0, v3, v1, ray, t_tmp, u, v) && t_tmp < t_min) {
        t_min = t_tmp;
        normal = math::Vector3D(0, -1, 0); // Facing down
        hit = true;
    }
    if (rayTriangleIntersect(v1, v3, v4, ray, t_tmp, u, v) && t_tmp < t_min) {
        t_min = t_tmp;
        normal = math::Vector3D(0, -1, 0); // Facing down
        hit = true;
    }
    
    // Rectangular face 2 (left side)
    if (rayTriangleIntersect(v0, v2, v3, ray, t_tmp, u, v) && t_tmp < t_min) {
        t_min = t_tmp;
        normal = math::Vector3D(-1, 1, 0).normalize(); // Approximate normal
        hit = true;
    }
    if (rayTriangleIntersect(v2, v5, v3, ray, t_tmp, u, v) && t_tmp < t_min) {
        t_min = t_tmp;
        normal = math::Vector3D(-1, 1, 0).normalize(); // Approximate normal
        hit = true;
    }
    
    // Rectangular face 3 (right side)
    if (rayTriangleIntersect(v1, v4, v2, ray, t_tmp, u, v) && t_tmp < t_min) {
        t_min = t_tmp;
        normal = math::Vector3D(1, 1, 0).normalize(); // Approximate normal
        hit = true;
    }
    if (rayTriangleIntersect(v2, v4, v5, ray, t_tmp, u, v) && t_tmp < t_min) {
        t_min = t_tmp;
        normal = math::Vector3D(1, 1, 0).normalize(); // Approximate normal
        hit = true;
    }
    
    return hit;
}

bool RayTracer::TriangularPrism::hits(RayTracer::Ray ray)
{
    math::Vector3D originToCenter(
        ray.origin.x - _center.x,
        ray.origin.y - _center.y,
        ray.origin.z - _center.z
    );
    math::Vector3D localOriginVec = applyInverseRotation(originToCenter);
    math::Vector3D localDirection = applyInverseRotation(ray.direction);
    math::Point3D localOrigin(
        _center.x + localOriginVec.x,
        _center.y + localOriginVec.y,
        _center.z + localOriginVec.z
    );
    RayTracer::Ray localRay(localOrigin, localDirection);
    double t_min = INFINITY;
    math::Vector3D normal;
    
    if (intersectTriangularPrism(localRay, t_min, normal)) {
        math::Point3D localHitPoint(
            localRay.origin.x + localRay.direction.x * t_min,
            localRay.origin.y + localRay.direction.y * t_min,
            localRay.origin.z + localRay.direction.z * t_min
        );
        math::Vector3D hitToCenter(
            localHitPoint.x - _center.x,
            localHitPoint.y - _center.y,
            localHitPoint.z - _center.z
        );
        math::Vector3D worldHitVec = applyRotation(hitToCenter);
        intersection.x = _center.x + worldHitVec.x;
        intersection.y = _center.y + worldHitVec.y;
        intersection.z = _center.z + worldHitVec.z;
        intersection.col = color;
        _normal = applyRotation(normal);
        return true;
    }
    return false;
}

bool RayTracer::TriangularPrism::hitsVerif(RayTracer::Ray ray)
{
    math::Vector3D originToCenter(
        ray.origin.x - _center.x,
        ray.origin.y - _center.y,
        ray.origin.z - _center.z
    );
    math::Vector3D localOriginVec = applyInverseRotation(originToCenter);
    math::Vector3D localDirection = applyInverseRotation(ray.direction);
    math::Point3D localOrigin(
        _center.x + localOriginVec.x,
        _center.y + localOriginVec.y,
        _center.z + localOriginVec.z
    );
    RayTracer::Ray localRay(localOrigin, localDirection);
    double t_min = INFINITY;
    math::Vector3D normal;
    return intersectTriangularPrism(localRay, t_min, normal);
}

math::Vector3D RayTracer::TriangularPrism::getIncidence()
{
    return _normal.normalize();
}

math::Point3D RayTracer::TriangularPrism::getPosition()
{
    return _center;
}