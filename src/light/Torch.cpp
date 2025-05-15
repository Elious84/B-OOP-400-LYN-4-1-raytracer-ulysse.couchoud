/*
** EPITECH PROJECT, 2025
** Untitled (Workspace)
** File description:
** Light
*/

#include "../../include/Torch.hpp"

Torch::Torch(math::Point3D origin, Color color, double intensity) : ALight(origin, color, intensity), _origin(origin)
{
}

Torch::~Torch()
{
}

void Torch::setOrigin(math::Point3D origin)
{
    _origin = origin;
}

math::Point3D Torch::getOrigin()
{
    return _origin;
}

double Torch::intensity_level(math::Point3D &intersection, math::Vector3D incidance)
{
    math::Vector3D inci = incidance / sqrt(incidance.dot(incidance));
    math::Vector3D light_Ray = intersection - _origin;

    double cos_value = inci.dot(light_Ray * -1);
    cos_value = std::clamp(cos_value, -1.0, 1.0);
    double angle = acos(cos_value);
    angle *= 180 / M_PI;

    return 1.0f - (angle / 180.0f);
}
