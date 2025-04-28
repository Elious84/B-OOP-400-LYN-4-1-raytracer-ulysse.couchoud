/*
** EPITECH PROJECT, 2025
** Untitled (Workspace)
** File description:
** Point3D
*/

#pragma once
#include "Include.hpp"
#include "Vector3D.hpp"

class Color {
    public:
        Color();
        ~Color();
        int r;
        int g;
        int b;
};

namespace math {
    class Point3D {
        public:
            Point3D(double x = 0, double y = 0, double z = 0);
            ~Point3D();
            Vector3D operator-(const math::Point3D &point);
            Point3D operator+(const math::Vector3D &vector);
            Point3D operator+=(const math::Vector3D &vector);
            Point3D operator*(const math::Vector3D &vector);
            double x;
            double y;
            double z;
            Color col;
        protected:
        private:
    };
}