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
            std::size_t length();
            Vector3D dott(Vector3D vector1, Vector3D vector2);
            Vector3D operator+(const Vector3D &vector);
            Vector3D operator+=(const Vector3D &vector);
            Vector3D operator-(const Vector3D &vector);
            Vector3D operator-=(const Vector3D &vector);
            Vector3D operator*(const Vector3D &vector);
            Vector3D operator*=(const Vector3D &vector);

            Vector3D operator*(const double value);
            Vector3D operator*=(const double value);
            Vector3D operator/(const double value);
            Vector3D operator/=(const double value);
            double x;
            double y;
            double z;
        protected:
        private:
    };    
}