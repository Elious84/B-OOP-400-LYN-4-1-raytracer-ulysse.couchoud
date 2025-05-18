/*
** EPITECH PROJECT, 2025
** B-OOP-400-LYN-4-1-raytracer-ulysse.couchoud
** File description:
** SierpinskiPyramid
*/

#include "../include/SierpinskiPyramid.hpp"
#include <cmath>

RayTracer::SierpinskiPyramid::SierpinskiPyramid(math::Point3D center, double size, int recursionDepth,
                                          math::Vector3D rotation)
{
    this->_center = center;
    this->_size = size;
    this->_recursionDepth = recursionDepth;
    this->_rotation = rotation;
    this->_normal = math::Vector3D(0, 1, 0);
    computeRotationMatrix();
    _triangles.clear(); // S'assurer que le vecteur est vide
    generateSierpinski();
}

RayTracer::SierpinskiPyramid::~SierpinskiPyramid()
{
}

void RayTracer::SierpinskiPyramid::computeRotationMatrix()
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

    // Combine rotation matrices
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
    // Compute inverse rotation matrix
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            _invRotationMatrix[i][j] = _rotationMatrix[j][i];
        }
    }
}

void RayTracer::SierpinskiPyramid::generateSierpinski()
{
    // Définir les sommets de la pyramide de base
    math::Point3D p0(_center.x - _size/2, _center.y, _center.z + _size/2); // Avant-gauche
    math::Point3D p1(_center.x + _size/2, _center.y, _center.z + _size/2); // Avant-droit
    math::Point3D p2(_center.x + _size/2, _center.y, _center.z - _size/2); // Arrière-droit
    math::Point3D p3(_center.x - _size/2, _center.y, _center.z - _size/2); // Arrière-gauche
    math::Point3D top(_center.x, _center.y + _size, _center.z); // Sommet
    
    // Créer la pyramide de Sierpinski initiale
    sierpinskiTetrahedron(p0, p1, p2, top, _recursionDepth);
    sierpinskiTetrahedron(p0, p3, p2, top, _recursionDepth);
}

void RayTracer::SierpinskiPyramid::sierpinskiTetrahedron(
    const math::Point3D& a, const math::Point3D& b, 
    const math::Point3D& c, const math::Point3D& d, int depth)
{
    if (depth == 0) {
        // Ajouter les triangles qui forment le tétraèdre
        addTriangle(a, b, c); // Base
        addTriangle(a, b, d); // Face avant
        addTriangle(b, c, d); // Face droite
        addTriangle(a, c, d); // Face gauche
        return;
    }
    
    // Calculer les points médians
    math::Point3D ab((a.x + b.x) / 2, (a.y + b.y) / 2, (a.z + b.z) / 2);
    math::Point3D bc((b.x + c.x) / 2, (b.y + c.y) / 2, (b.z + c.z) / 2);
    math::Point3D ca((c.x + a.x) / 2, (c.y + a.y) / 2, (c.z + a.z) / 2);
    math::Point3D ad((a.x + d.x) / 2, (a.y + d.y) / 2, (a.z + d.z) / 2);
    math::Point3D bd((b.x + d.x) / 2, (b.y + d.y) / 2, (b.z + d.z) / 2);
    math::Point3D cd((c.x + d.x) / 2, (c.y + d.y) / 2, (c.z + d.z) / 2);
    
    // Créer les sous-tétraèdres
    sierpinskiTetrahedron(a, ab, ca, ad, depth - 1);
    sierpinskiTetrahedron(ab, b, bc, bd, depth - 1);
    sierpinskiTetrahedron(ca, bc, c, cd, depth - 1);
    sierpinskiTetrahedron(ad, bd, cd, d, depth - 1);
}

void RayTracer::SierpinskiPyramid::addTriangle(const math::Point3D& v0, const math::Point3D& v1, 
                                          const math::Point3D& v2)
{
    Triangle tri;
    tri.v0 = v0;
    tri.v1 = v1;
    tri.v2 = v2;
    
    // Calculer la normale avec produit vectoriel
    math::Vector3D edge1(v1.x - v0.x, v1.y - v0.y, v1.z - v0.z);
    math::Vector3D edge2(v2.x - v0.x, v2.y - v0.y, v2.z - v0.z);
    
    // Produit vectoriel manuel
    math::Vector3D cross(
        edge1.y * edge2.z - edge1.z * edge2.y,
        edge1.z * edge2.x - edge1.x * edge2.z,
        edge1.x * edge2.y - edge1.y * edge2.x
    );
    
    double length = sqrt(cross.x * cross.x + cross.y * cross.y + cross.z * cross.z);
    if (length > 0) {
        tri.normal = math::Vector3D(cross.x / length, cross.y / length, cross.z / length);
    } else {
        tri.normal = math::Vector3D(0, 1, 0); // Normale par défaut
    }
    
    _triangles.push_back(tri);
}

math::Vector3D RayTracer::SierpinskiPyramid::applyRotation(const math::Vector3D& v) const
{
    math::Vector3D result;
    result.x = _rotationMatrix[0][0] * v.x + _rotationMatrix[0][1] * v.y + _rotationMatrix[0][2] * v.z;
    result.y = _rotationMatrix[1][0] * v.x + _rotationMatrix[1][1] * v.y + _rotationMatrix[1][2] * v.z;
    result.z = _rotationMatrix[2][0] * v.x + _rotationMatrix[2][1] * v.y + _rotationMatrix[2][2] * v.z;
    return result;
}

math::Vector3D RayTracer::SierpinskiPyramid::applyInverseRotation(const math::Vector3D& v) const
{
    math::Vector3D result;
    result.x = _invRotationMatrix[0][0] * v.x + _invRotationMatrix[0][1] * v.y + _invRotationMatrix[0][2] * v.z;
    result.y = _invRotationMatrix[1][0] * v.x + _invRotationMatrix[1][1] * v.y + _invRotationMatrix[1][2] * v.z;
    result.z = _invRotationMatrix[2][0] * v.x + _invRotationMatrix[2][1] * v.y + _invRotationMatrix[2][2] * v.z;
    return result;
}

bool RayTracer::SierpinskiPyramid::rayTriangleIntersect(const Triangle& triangle, const RayTracer::Ray &ray, 
                                                   double &t, double &u, double &v) const
{
    const math::Point3D& v0 = triangle.v0;
    const math::Point3D& v1 = triangle.v1;
    const math::Point3D& v2 = triangle.v2;
    
    math::Vector3D v0v1(v1.x - v0.x, v1.y - v0.y, v1.z - v0.z);
    math::Vector3D v0v2(v2.x - v0.x, v2.y - v0.y, v2.z - v0.z);
    
    // Calcul du produit vectoriel manuellement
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

bool RayTracer::SierpinskiPyramid::hits(RayTracer::Ray ray)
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
    math::Vector3D hit_normal;
    bool hit = false;
    
    // Vérifier l'intersection avec tous les triangles
    for (const auto& triangle : _triangles) {
        double t, u, v;
        if (rayTriangleIntersect(triangle, localRay, t, u, v) && t < t_min) {
            t_min = t;
            hit_normal = triangle.normal;
            hit = true;
        }
    }
    
    if (hit) {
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
        _normal = applyRotation(hit_normal);
        return true;
    }
    return false;
}

bool RayTracer::SierpinskiPyramid::hitsVerif(RayTracer::Ray ray)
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
    
    // Vérifier l'intersection avec tous les triangles
    for (const auto& triangle : _triangles) {
        double t, u, v;
        if (rayTriangleIntersect(triangle, localRay, t, u, v)) {
            return true;
        }
    }
    
    return false;
}

math::Vector3D RayTracer::SierpinskiPyramid::getIncidence()
{
    return _normal.normalize();
}

math::Point3D RayTracer::SierpinskiPyramid::getPosition()
{
    return _center;
}