/* ------------------------------------------------------------------------------------ *
 *                                                                                      *
 * EPITECH PROJECT - Thu, May, 2025                                                     *
 * Title           - B-OOP-400-LYN-4-1-raytracer-ulysse.couchoud                        *
 * Description     -                                                                    *
 *     AMaterials                                                                       *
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

#ifndef INCLUDED_AMATERIALS_HPP
    #define INCLUDED_AMATERIALS_HPP

#include "IMaterials.hpp"
#include "Color.hpp"
#include "Float3D.hpp"

class AMaterials : public IMaterials
{
    private:
    protected:
        float3D ambient;
        float3D diffuse;
        float3D specular;
        float shininess;
        float reflectivity;
        float transparency;   // Niveau de transparence (0.0 = opaque, 1.0 = totalement transparent)
        float refractiveIndex; // Indice de réfraction (1.0 = air, ~1.5 = verre)
    public:
        AMaterials(float3D ambient = {0, 0, 0},
                  float3D diffuse = {0, 0, 0},
                  float3D specular = {0, 0, 0},
                  float shininess = 0.0f,
                  float reflectivity = 0.0f,
                  float transparency = 0.0f,
                  float refractiveIndex = 1.0f);
        ~AMaterials() = default;

        void setColor(ColorRGB color);

        float3D getAmbient() const { return ambient; }
        float3D getDiffuse() const { return diffuse; }
        float3D getSpecular() const { return specular; }
        float getShininess() const { return shininess; }
        float getReflectivity() const { return reflectivity; }
        float getTransparency() const { return transparency; }
        float getRefractiveIndex() const { return refractiveIndex; }

        void setAmbient(const float3D& value) { ambient = value; }
        void setDiffuse(const float3D& value) { diffuse = value; }
        void setSpecular(const float3D& value) { specular = value; }
        void setShininess(float value) { shininess = value; }
        void setReflectivity(float value) { reflectivity = value; }
        void setTransparency(float value) { transparency = value; }
        void setRefractiveIndex(float value) { refractiveIndex = value; }

        void setAmbient(float r, float g, float b) { ambient = {r, g, b}; }
        void setDiffuse(float r, float g, float b) { diffuse = {r, g, b}; }
        void setSpecular(float r, float g, float b) { specular = {r, g, b}; }

    static AMaterials Default() {
        return AMaterials(
            {0.6f, 0.6f, 0.6f},
            {0.8f, 0.8f, 0.8f},
            {0.5f, 0.9f, 0.5f},
            76.0f,
            0.0f,
            0.0f,
            1.0f
        );
    }

    static AMaterials Glass() {
        return AMaterials(
            {0.1f, 0.1f, 0.1f},      // ambient
            {0.1f, 0.1f, 0.1f},      // diffuse
            {0.9f, 0.9f, 0.9f},      // specular
            128.0f,                  // shininess
            0.1f,                    // reflectivity (réduite car transparent)
            0.9f,                    // transparence
            1.5f                     // indice de réfraction pour le verre
        );
    }
};

#endif
