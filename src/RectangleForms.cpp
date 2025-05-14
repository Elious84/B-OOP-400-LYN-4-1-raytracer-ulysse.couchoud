/*
** EPITECH PROJECT, 2025
** B-OOP-400-LYN-4-1-raytracer-ulysse.couchoud
** File description:
** RectangleFroms
*/

#include "../include/RectangleFroms.hpp"
#include <cmath>

RayTracer::RectangleFroms::RectangleFroms(math::Point3D center, math::Vector3D size, math::Vector3D rotation)
{
    this->_center = center;
    this->_size = size;
    this->_rotation = rotation;
    this->_normal = math::Vector3D(0, 1, 0); // Normal default
    
    // Convertir les degrés en radians et initialiser la matrice de rotation
    computeRotationMatrix();
}

RayTracer::RectangleFroms::~RectangleFroms()
{
}

void RayTracer::RectangleFroms::computeRotationMatrix()
{
    // Convertir les angles de rotation en radians
    double rx = _rotation.x * M_PI / 180.0;
    double ry = _rotation.y * M_PI / 180.0;
    double rz = _rotation.z * M_PI / 180.0;
    
    // Rotation autour de l'axe X
    double rotX[3][3] = {
        {1, 0, 0},
        {0, cos(rx), -sin(rx)},
        {0, sin(rx), cos(rx)}
    };
    
    // Rotation autour de l'axe Y
    double rotY[3][3] = {
        {cos(ry), 0, sin(ry)},
        {0, 1, 0},
        {-sin(ry), 0, cos(ry)}
    };
    
    // Rotation autour de l'axe Z
    double rotZ[3][3] = {
        {cos(rz), -sin(rz), 0},
        {sin(rz), cos(rz), 0},
        {0, 0, 1}
    };
    
    // Matrice temporaire pour la multiplication
    double temp[3][3] = {0};
    double result[3][3] = {0};
    
    // Multiplication: rotZ * rotY
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            for (int k = 0; k < 3; k++) {
                temp[i][j] += rotZ[i][k] * rotY[k][j];
            }
        }
    }
    
    // Multiplication: (rotZ * rotY) * rotX
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            for (int k = 0; k < 3; k++) {
                result[i][j] += temp[i][k] * rotX[k][j];
            }
        }
    }
    
    // Stocker la matrice de rotation finale
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            _rotationMatrix[i][j] = result[i][j];
        }
    }
    
    // Calculer la matrice inverse (transposée pour une matrice de rotation)
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            _invRotationMatrix[i][j] = _rotationMatrix[j][i];
        }
    }
}

math::Vector3D RayTracer::RectangleFroms::applyRotation(const math::Vector3D& v) const
{
    math::Vector3D result;
    
    result.x = _rotationMatrix[0][0] * v.x + _rotationMatrix[0][1] * v.y + _rotationMatrix[0][2] * v.z;
    result.y = _rotationMatrix[1][0] * v.x + _rotationMatrix[1][1] * v.y + _rotationMatrix[1][2] * v.z;
    result.z = _rotationMatrix[2][0] * v.x + _rotationMatrix[2][1] * v.y + _rotationMatrix[2][2] * v.z;
    
    return result;
}

math::Vector3D RayTracer::RectangleFroms::applyInverseRotation(const math::Vector3D& v) const
{
    math::Vector3D result;
    
    result.x = _invRotationMatrix[0][0] * v.x + _invRotationMatrix[0][1] * v.y + _invRotationMatrix[0][2] * v.z;
    result.y = _invRotationMatrix[1][0] * v.x + _invRotationMatrix[1][1] * v.y + _invRotationMatrix[1][2] * v.z;
    result.z = _invRotationMatrix[2][0] * v.x + _invRotationMatrix[2][1] * v.y + _invRotationMatrix[2][2] * v.z;
    
    return result;
}

bool RayTracer::RectangleFroms::intersectAABB(const RayTracer::Ray& ray, double& t_min, math::Vector3D& normal) const
{
    // Limites de la boîte alignée sur les axes
    double min_x = _center.x - _size.x/2;
    double min_y = _center.y - _size.y/2;
    double min_z = _center.z - _size.z/2;
    double max_x = _center.x + _size.x/2;
    double max_y = _center.y + _size.y/2;
    double max_z = _center.z + _size.z/2;
    
    // Calcul des intersections avec les 6 faces de la boîte
    double tx1 = (min_x - ray.origin.x) / ray.direction.x;
    double tx2 = (max_x - ray.origin.x) / ray.direction.x;
    double ty1 = (min_y - ray.origin.y) / ray.direction.y;
    double ty2 = (max_y - ray.origin.y) / ray.direction.y;
    double tz1 = (min_z - ray.origin.z) / ray.direction.z;
    double tz2 = (max_z - ray.origin.z) / ray.direction.z;
    
    // Gérer le cas où la direction est proche de zéro
    double epsilon = 1e-6;
    if (std::fabs(ray.direction.x) < epsilon) {
        tx1 = -INFINITY;
        tx2 = INFINITY;
    }
    if (std::fabs(ray.direction.y) < epsilon) {
        ty1 = -INFINITY;
        ty2 = INFINITY;
    }
    if (std::fabs(ray.direction.z) < epsilon) {
        tz1 = -INFINITY;
        tz2 = INFINITY;
    }
    
    // Trouver les points d'entrée et de sortie
    double tmin = std::min(tx1, tx2);
    double tmax = std::max(tx1, tx2);
    double tymin = std::min(ty1, ty2);
    double tymax = std::max(ty1, ty2);
    
    if (tmin > tymax || tymin > tmax)
        return false;
    
    if (tymin > tmin)
        tmin = tymin;
    
    if (tymax < tmax)
        tmax = tymax;
    
    double tzmin = std::min(tz1, tz2);
    double tzmax = std::max(tz1, tz2);
    
    if (tmin > tzmax || tzmin > tmax)
        return false;
    
    if (tzmin > tmin)
        tmin = tzmin;
    
    if (tzmax < tmax)
        tmax = tzmax;
    
    // Vérifier que l'intersection est devant le rayon
    if (tmax < 0)
        return false;
    
    // Si le rayon est à l'intérieur de la boîte, prendre le point de sortie
    t_min = (tmin < 0) ? tmax : tmin;
    
    // Déterminer la normale au point d'intersection
    // On doit créer le point d'intersection sans utiliser d'opérateur +
    math::Point3D hitPoint(
        ray.origin.x + ray.direction.x * t_min,
        ray.origin.y + ray.direction.y * t_min,
        ray.origin.z + ray.direction.z * t_min
    );
    
    // Calculer la normale en fonction de la face touchée
    double dx1 = std::fabs(hitPoint.x - min_x);
    double dx2 = std::fabs(hitPoint.x - max_x);
    double dy1 = std::fabs(hitPoint.y - min_y);
    double dy2 = std::fabs(hitPoint.y - max_y);
    double dz1 = std::fabs(hitPoint.z - min_z);
    double dz2 = std::fabs(hitPoint.z - max_z);
    
    double minDist = dx1;
    normal = math::Vector3D(-1, 0, 0);
    
    if (dx2 < minDist) { minDist = dx2; normal = math::Vector3D(1, 0, 0); }
    if (dy1 < minDist) { minDist = dy1; normal = math::Vector3D(0, -1, 0); }
    if (dy2 < minDist) { minDist = dy2; normal = math::Vector3D(0, 1, 0); }
    if (dz1 < minDist) { minDist = dz1; normal = math::Vector3D(0, 0, -1); }
    if (dz2 < minDist) { normal = math::Vector3D(0, 0, 1); }
    
    return true;
}

bool RayTracer::RectangleFroms::hits(RayTracer::Ray ray)
{
    // Transformer le rayon dans l'espace local non-rotatif
    // On crée un nouveau ray dans l'espace local
    math::Vector3D originToCenter(
        ray.origin.x - _center.x,
        ray.origin.y - _center.y,
        ray.origin.z - _center.z
    );
    
    // Appliquer la rotation inverse au vecteur
    math::Vector3D localOriginVec = applyInverseRotation(originToCenter);
    math::Vector3D localDirection = applyInverseRotation(ray.direction);
    
    // Créer un nouveau ray avec l'origine transformée
    math::Point3D localOrigin(
        _center.x + localOriginVec.x,
        _center.y + localOriginVec.y,
        _center.z + localOriginVec.z
    );
    
    RayTracer::Ray localRay(localOrigin, localDirection);
    
    // Calculer l'intersection avec la boîte alignée sur les axes
    double t_min;
    math::Vector3D normal;
    
    if (intersectAABB(localRay, t_min, normal)) {
        // Calculer le point d'intersection
        math::Point3D localHitPoint(
            localRay.origin.x + localRay.direction.x * t_min,
            localRay.origin.y + localRay.direction.y * t_min,
            localRay.origin.z + localRay.direction.z * t_min
        );
        
        // Calculer le vecteur entre le centre et le point d'intersection local
        math::Vector3D hitToCenter(
            localHitPoint.x - _center.x,
            localHitPoint.y - _center.y,
            localHitPoint.z - _center.z
        );
        
        // Appliquer la rotation pour obtenir le vecteur dans l'espace mondial
        math::Vector3D worldHitVec = applyRotation(hitToCenter);
        
        // Calculer le point d'intersection mondial
        intersection.x = _center.x + worldHitVec.x;
        intersection.y = _center.y + worldHitVec.y;
        intersection.z = _center.z + worldHitVec.z;
        intersection.col = color;
        
        // Transformer également la normale
        _normal = applyRotation(normal);
        
        return true;
    }
    
    return false;
}

bool RayTracer::RectangleFroms::hitsVerif(RayTracer::Ray ray)
{
    // Même logique que hits(), mais sans stocker les résultats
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
    
    double t_min;
    math::Vector3D normal;
    
    return intersectAABB(localRay, t_min, normal);
}

math::Vector3D RayTracer::RectangleFroms::getIncidence()
{
    return _normal.normalize();
}

math::Point3D RayTracer::RectangleFroms::getPosition()
{
    return _center;
}