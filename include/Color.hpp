/* ------------------------------------------------------------------------------------ *
 *                                                                                      *
 * EPITECH PROJECT - Wed, Apr, 2025                                                     *
 * Title           - B-OOP-400-LYN-4-1-raytracer-ulysse.couchoud                        *
 * Description     -                                                                    *
 *     Color                                                                            *
 *                                                                                      *
 * ------------------------------------------------------------------------------------ *
 *                                                                                      *
 *         ░        ░       ░░        ░        ░        ░░      ░░  ░░░░  ░             *
 *         ▒  ▒▒▒▒▒▒▒  ▒▒▒▒  ▒▒▒▒  ▒▒▒▒▒▒▒  ▒▒▒▒  ▒▒▒▒▒▒▒  ▒▒▒▒  ▒  ▒▒▒▒  ▒             *
 *         ▓      ▓▓▓       ▓▓▓▓▓  ▓▓▓▓▓▓▓  ▓▓▓▓      ▓▓▓  ▓▓▓▓▓▓▓        ▓             *
 *         █  ███████  ██████████  ███████  ████  ███████  ████  █  ████  █             *
 *         █        █  ███████        ████  ████        ██      ██  ████  █             *
 *                                                                                      *
 * ------------------------------------------------------------------------------------ */

#ifndef INCLUDED_COLOR_HPP
    #define INCLUDED_COLOR_HPP

#include <iostream>
#include <algorithm>
#include <cmath>
#include "Float3D.hpp" // Include the new header

class ColorRGB
{
    private:
    protected:
    public:
        std::size_t _r;
        std::size_t _g;
        std::size_t _b;
        ColorRGB();
        ColorRGB(std::size_t r, std::size_t g, std::size_t b);
        ~ColorRGB();
};

class ColorHSL
{
    private:
    protected:
    public:
        double _h;
        double _s;
        double _l;
        ColorHSL();
        ColorHSL(double h, double s, double l);
        ~ColorHSL();
};

class Color
{
    private:
    protected:
    public:
        Color();
        Color(ColorRGB color);
        ~Color();

        static std::size_t rogn(std::size_t value);
        static ColorHSL RGB_to_HSL(ColorRGB rgb);
        static ColorRGB HSL_to_RGB(ColorHSL hsl);

        ColorRGB _color;

        Color operator+(const Color& other) const {
            ColorRGB result(
                rogn(_color._r + other._color._r),
                rogn(_color._g + other._color._g),
                rogn(_color._b + other._color._b)
            );
            return Color(result);
        }

        Color operator*(const double factor) const {
            ColorRGB result(
                rogn(_color._r * factor),
                rogn(_color._g * factor),
                rogn(_color._b * factor)
            );
            return Color(result);
        }

        Color operator*(const Color& other) const {
            ColorRGB result(
                rogn((_color._r * other._color._r) / 255),
                rogn((_color._g * other._color._g) / 255),
                rogn((_color._b * other._color._b) / 255)
            );
            return Color(result);
        }

        // Convert float3D to Color
        Color(const float3D& f3d) {
            _color = ColorRGB(
                rogn(f3d.r * 255.0f),
                rogn(f3d.g * 255.0f), 
                rogn(f3d.b * 255.0f)
            );
        }
    
        // Multiply Color by float3D
        Color operator*(const float3D& f3d) const {
            ColorRGB result(
                rogn(_color._r * f3d.r),
                rogn(_color._g * f3d.g),
                rogn(_color._b * f3d.b)
            );
            return Color(result);
        }
    
        // Convert Color to float3D
        float3D toFloat3D() const {
            return {
                static_cast<float>(_color._r) / 255.0f,
                static_cast<float>(_color._g) / 255.0f,
                static_cast<float>(_color._b) / 255.0f
            };
        }
};

#endif
