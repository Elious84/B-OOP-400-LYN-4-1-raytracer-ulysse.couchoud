#ifndef INCLUDED_FLOAT3D_HPP
#define INCLUDED_FLOAT3D_HPP

#include <algorithm>
#include <cmath>

// Forward declaration of Color class
class Color;

struct float3D
{
    float r;
    float g;
    float b;

    float3D(float r = 0.0f, float g = 0.0f, float b = 0.0f) : r(r), g(g), b(b) {}

    // Addition operator
    float3D operator+(const float3D& other) const {
        return {r + other.r, g + other.g, b + other.b};
    }

    // Scalar multiplication
    float3D operator*(const float factor) const {
        return {r * factor, g * factor, b * factor};
    }

    // Component-wise multiplication
    float3D operator*(const float3D& other) const {
        return {r * other.r, g * other.g, b * other.b};
    }

    // Division by scalar
    float3D operator/(const float divisor) const {
        float invDiv = 1.0f / divisor;
        return {r * invDiv, g * invDiv, b * invDiv};
    }

    // Compound assignment operators
    float3D& operator+=(const float3D& other) {
        r += other.r; g += other.g; b += other.b;
        return *this;
    }

    float3D& operator*=(const float factor) {
        r *= factor; g *= factor; b *= factor;
        return *this;
    }

    // Utility for clamping values
    void clamp(float min = 0.0f, float max = 1.0f) {
        r = std::min(std::max(r, min), max);
        g = std::min(std::max(g, min), max);
        b = std::min(std::max(b, min), max);
    }
};

#endif