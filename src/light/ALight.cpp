/* ------------------------------------------------------------------------------------ *
 *                                                                                      *
 * EPITECH PROJECT - Sat, May, 2025                                                     *
 * Title           - B-OOP-400-LYN-4-1-raytracer-ulysse.couchoud                        *
 * Description     -                                                                    *
 *     Alight                                                                           *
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

#include "../../include/ALight.hpp"

ALight::ALight(math::Point3D position, Color color, double intensity)
    : position(position), color(color), intensity(intensity)
{
    ambient = 0.4f;
    diffuse = 0.8f;
}

void ALight::setPosition(const math::Point3D& pos)
{
    position = pos;
}

void ALight::setColor(const Color& col)
{
    color = col;
}

void ALight::setIntensity(double intens)
{
    intensity = intens;
}

void ALight::setAmbient(float amb)
{
    ambient = amb;
}

void ALight::setDiffuse(float diff)
{
    diffuse = diff;
}

math::Point3D ALight::getPosition() const
{
    return position;
}

Color ALight::getColor() const
{
    return color;
}

double ALight::getIntensity() const
{
    return intensity;
}

float ALight::getAmbient() const
{
    return ambient;
}

float ALight::getDiffuse() const
{
    return diffuse;
}

Color ALight::calculatePhong(const math::Point3D& intersection,
                            const math::Vector3D& normal,
                            const math::Vector3D& viewDir,
                            const AMaterials& material,
                            const Color &surfaceAlbedo)
{
    math::Vector3D lightDir = (position - intersection);
    double distance = lightDir.length();
    lightDir = lightDir * (1.0 / distance);

    // Calcul de la composante diffuse avec l'albédo de surface
    double diff = std::max(normal.dot(lightDir), 0.0);
    Color diffuse = surfaceAlbedo * material.getDiffuse() * (diff * intensity);

    // Calcul de la composante spéculaire (non influencée par l'albédo)
    math::Vector3D reflection = lightDir - normal * (2.0 * normal.dot(lightDir));
    double spec = std::pow(std::max(viewDir.dot(reflection), 0.0), material.getShininess());
    Color specular = color * material.getSpecular() * (spec * intensity);

    // Calcul de la composante ambiante (non influencée par l'albédo)
    Color ambient = color * material.getAmbient() * (intensity * getAmbient());

    // Atténuation en fonction de la distance
    double attenuation = 1.0 / (1.0 + 0.09 * distance + 0.032 * distance * distance);

    // Combinaison des composantes avec atténuation
    return (diffuse + specular * getDiffuse()) * attenuation + ambient;
}
