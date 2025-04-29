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

        std::size_t rogn(std::size_t value);
        ColorHSL RGB_to_HSL(ColorRGB rgb);
        ColorRGB HSL_to_RGB(ColorHSL hsl);

        ColorRGB _color;
};

#endif
