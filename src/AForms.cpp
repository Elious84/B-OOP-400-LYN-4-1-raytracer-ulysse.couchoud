/* ------------------------------------------------------------------------------------ *
 *                                                                                      *
 * EPITECH PROJECT - Wed, Apr, 2025                                                     *
 * Title           - B-OOP-400-LYN-4-1-raytracer-ulysse.couchoud                        *
 * Description     -                                                                    *
 *     AForms                                                                           *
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

#include "../include/AForms.hpp"

AForms::AForms() : intersection(), color(), material(AMaterials::Ceramic())
{
}

math::Point3D &AForms::getIntersection()
{
    return intersection;
}

Color &AForms::getColor()
{
    return color;
}

void AForms::setColor(Color col)
{
    color = col;
}

AMaterials &AForms::getMaterial()
{
    return material;
}

void AForms::setMaterial(AMaterials material)
{
    this->material = material;
}



