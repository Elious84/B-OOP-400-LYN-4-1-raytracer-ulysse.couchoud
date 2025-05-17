/* ------------------------------------------------------------------------------------ *
 *                                                                                      *
 * EPITECH PROJECT - Thu, May, 2025                                                     *
 * Title           - B-OOP-400-LYN-4-1-raytracer-ulysse.couchoud                        *
 * Description     -                                                                    *
 *     AMaterials                                                                       *
 *                                                                                      *
 * ------------------------------------------------------------------------------------ *
 *                                                                                      *
 *             ███████╗██████╗ ██╗████████╗███████╗ ██████╗██╗  ██╗                     *
 *             ██╔════╝██╔══██╗██║╚══██╔══╝██╔════╝██╔════╝██║  ██║                     *
 *             █████╗  ██████╔╝██║   ██║   █████╗  ██║     ███████║                     *
 *             ██╔══╝  ██╔═══╝ ██║   ██║   ██╔══╝  ██║     ██╔══██║                     *
 *             ███████╗██║     ██║   ██║   ███████╗╚██████╗██║  ██║                     *
 *             ╚══════╝╚═╝     ╚═╝   ╚═╝   ╚══════╝ ╚═════╝╚═╝  ╚═╝                     *
 *                                                                                      *
 * ------------------------------------------------------------------------------------ */

#include "../include/AMaterials.hpp"

AMaterials::AMaterials(float3D ambient, float3D diffuse, float3D specular,
                     float shininess, float reflectivity,
                     float transparency, float refractiveIndex)
{
    this->ambient = ambient;
    this->diffuse = diffuse;
    this->specular = specular;
    this->shininess = shininess;
    this->reflectivity = reflectivity;
    this->transparency = transparency;
    this->refractiveIndex = refractiveIndex;
}

void AMaterials::setColor(ColorRGB color)
{
    this->ambient = {this->ambient.r * color._r / 255.0f, this->ambient.g * color._g / 255.0f, this->ambient.b * color._b / 255.0f};
    this->diffuse = {this->diffuse.r * color._r / 255.0f, this->diffuse.g * color._g / 255.0f, this->diffuse.b * color._b / 255.0f};
    this->specular = {this->specular.r * color._r / 255.0f, this->specular.g * color._g / 255.0f, this->specular.b * color._b / 255.0f};
}
