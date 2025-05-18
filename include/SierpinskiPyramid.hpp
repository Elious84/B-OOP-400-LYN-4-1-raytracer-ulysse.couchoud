/*
** EPITECH PROJECT, 2025
** B-OOP-400-LYN-4-1-raytracer-ulysse.couchoud
** File description:
** SierpinskiPyramid
*/

#ifndef SIERPINSKIPYRAMID_HPP_
#define SIERPINSKIPYRAMID_HPP_

#include "AForms.hpp"
#include "Point3D.hpp"
#include "Ray.hpp"
#include "Vector3D.hpp"
#include <vector>

namespace RayTracer
{
    class SierpinskiPyramid : public AForms
    {
        public:
            SierpinskiPyramid(math::Point3D center, double size, int recursionDepth,
                math::Vector3D rotation);
            ~SierpinskiPyramid();

            bool hits(RayTracer::Ray ray) override;
            bool hitsVerif(RayTracer::Ray ray) override;
            math::Vector3D getIncidence() override;
            math::Point3D getPosition() override;

        private:
            struct Triangle {
                math::Point3D v0, v1, v2;
                math::Vector3D normal;
            };

            math::Point3D _center;
            double _size;
            int _recursionDepth;
            math::Vector3D _rotation;
            math::Vector3D _normal;
            std::vector<Triangle> _triangles;

            double _rotationMatrix[3][3];
            double _invRotationMatrix[3][3];

            void computeRotationMatrix();
            void generateSierpinski();
            void sierpinskiTetrahedron(const math::Point3D& a, const math::Point3D& b, 
                                      const math::Point3D& c, const math::Point3D& d, int depth);
            void addTriangle(const math::Point3D& v0, const math::Point3D& v1, 
                            const math::Point3D& v2);
            math::Vector3D applyRotation(const math::Vector3D &v) const;
            math::Vector3D applyInverseRotation(const math::Vector3D &v) const;
            bool rayTriangleIntersect(const Triangle& triangle, const RayTracer::Ray &ray, 
                                     double &t, double &u, double &v) const;
    };
}

#endif