/*
** EPITECH PROJECT, 2025
** Untitled (Workspace)
** File description:
** Light
*/

#include "../include/Light.hpp"

Light::Light(math::Point3D origin) : _origin(origin)
{
}

Light::~Light()
{
}

void Light::setOrigin(math::Point3D origin)
{
    _origin = origin;
}

math::Point3D Light::getOrigin()
{
    return _origin;
}

void Light::intensity_level(math::Point3D &intersection, math::Vector3D incidance)
{
    math::Vector3D inci = incidance / sqrt(incidance.dot(incidance));
    math::Vector3D light_Ray = intersection - _origin;

    double cos_value = inci.dot(light_Ray * -1);
    cos_value = std::clamp(cos_value, -1.0, 1.0);
    double angle = acos(cos_value);
    angle *= 180 / M_PI;


    ColorHSL tmp = intersection.col.RGB_to_HSL(intersection.col._color);
    double lim = tmp._l * 0.2;
    double intensity = std::min((1 - (angle / 180)), tmp._l);

    intensity = std::max(intensity, lim);
    tmp._l = intensity;
    intersection.col._color = intersection.col.HSL_to_RGB(tmp);
}
