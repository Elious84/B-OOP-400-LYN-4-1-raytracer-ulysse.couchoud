/* ------------------------------------------------------------------------------------ *
 *                                                                                      *
 * EPITECH PROJECT - Wed, Apr, 2025                                                     *
 * Title           - B-OOP-400-LYN-4-1-raytracer-ulysse.couchoud                        *
 * Description     -                                                                    *
 *     Color                                                                            *
 *                                                                                      *
 * ------------------------------------------------------------------------------------ *
 *                                                                                      *
 *       _|_|_|_|  _|_|_|    _|_|_|  _|_|_|_|_|  _|_|_|_|    _|_|_|  _|    _|           *
 *       _|        _|    _|    _|        _|      _|        _|        _|    _|           *
 *       _|_|_|    _|_|_|      _|        _|      _|_|_|    _|        _|_|_|_|           *
 *       _|        _|          _|        _|      _|        _|        _|    _|           *
 *       _|_|_|_|  _|        _|_|_|      _|      _|_|_|_|    _|_|_|  _|    _|           *
 *                                                                                      *
 * ------------------------------------------------------------------------------------ */

#include "../include/Color.hpp"

ColorRGB::ColorRGB()
{
    _r = 255;
    _g = 255;
    _b = 255;
}

ColorRGB::ColorRGB(std::size_t r, std::size_t g, std::size_t b)
{
    _r = r;
    _g = g;
    _b = b;
}

ColorRGB::~ColorRGB()
{
}

ColorHSL::ColorHSL()
{
    _h = 0;
    _s = 0;
    _l = 0;
}

ColorHSL::ColorHSL(double h, double s, double l)
{
    _h = h;
    _s = s;
    _l = l;
}

ColorHSL::~ColorHSL()
{
}

Color::Color() : _color()
{
}

Color::Color(ColorRGB color)
{
    _color = color;
}

Color::~Color()
{
}

std::size_t Color::rogn(std::size_t value)
{
    return std::min(static_cast<std::size_t>(255), std::max(static_cast<std::size_t>(0), value));
}

ColorRGB Color::HSL_to_RGB(ColorHSL hsl)
{
    double r, g, b;

    auto hue2rgb = [](double p, double q, double t) -> double {
        if (t < 0) t += 1;
        if (t > 1) t -= 1;
        if (t < 1.0/6) return p + (q - p) * 6 * t;
        if (t < 1.0/2) return q;
        if (t < 2.0/3) return p + (q - p) * (2.0/3 - t) * 6;
        return p;
    };

    if (hsl._s == 0) {
        r = g = b = hsl._l;
    } else {
        double q = hsl._l < 0.5 ? hsl._l * (1 + hsl._s) : hsl._l + hsl._s - hsl._l * hsl._s;
        double p = 2 * hsl._l - q;
        r = hue2rgb(p, q, hsl._h + 1.0/3);
        g = hue2rgb(p, q, hsl._h);
        b = hue2rgb(p, q, hsl._h - 1.0/3);
    }

    return {
        rogn(static_cast<int>(r * 255)),
        rogn(static_cast<int>(g * 255)),
        rogn(static_cast<int>(b * 255))
    };
}

ColorHSL Color::RGB_to_HSL(ColorRGB rgb)
{
    double r = rgb._r / 255.0;
    double g = rgb._g / 255.0;
    double b = rgb._b / 255.0;

    double maxVal = std::max({r, g, b});
    double minVal = std::min({r, g, b});
    double h, s, l;
    l = (maxVal + minVal) / 2.0;

    if (maxVal == minVal) {
        h = s = 0.0;
    } else {
        double d = maxVal - minVal;
        s = l > 0.5 ? d / (2.0 - maxVal - minVal) : d / (maxVal + minVal);

        if (maxVal == r)
            h = (g - b) / d + (g < b ? 6 : 0);
        else if (maxVal == g)
            h = (b - r) / d + 2;
        else
            h = (r - g) / d + 4;

        h /= 6.0;
    }

    return {h, s, l};
}
