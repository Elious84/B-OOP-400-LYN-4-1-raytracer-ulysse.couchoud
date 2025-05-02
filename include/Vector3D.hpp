/*
** EPITECH PROJECT, 2025
** Untitled (Workspace)
** File description:
** Vector3D
*/

#pragma once
#include "Include.hpp"

namespace math {
    class Vector3D {
        public:
            Vector3D(double x = 0, double y = 0, double z = 0);
            ~Vector3D();
            double length();
            double dot(const Vector3D &vector) const;
            math::Vector3D normalize() const;
            Vector3D operator+(const Vector3D &vector) const;
            Vector3D operator+=(const Vector3D &vector);
            Vector3D operator-(const Vector3D &vector) const;
            Vector3D operator-=(const Vector3D &vector);
            Vector3D operator*(const Vector3D &vector) const;
            Vector3D operator*=(const Vector3D &vector);
            Vector3D operator/(const Vector3D &vector) const;

            Vector3D operator*(const double value) const;
            Vector3D operator*=(const double value);
            Vector3D operator/(const double value) const;
            Vector3D operator/=(const double value);
            double x;
            double y;
            double z;
        protected:
        private:
    };
}