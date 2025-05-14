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
#include "Float3D.hpp" // Include the new header

class AMaterials : public IMaterials
{
    private:
    protected:
        float3D ambient;
        float3D diffuse;
        float3D specular;
        float shininess;
        float reflectivity; // Add this new property
    public:
        AMaterials(float3D ambient = {0, 0, 0},
                  float3D diffuse = {0, 0, 0},
                  float3D specular = {0, 0, 0},
                  float shininess = 0.0f,
                  float reflectivity = 0.0f);
        ~AMaterials() = default;

        void setColor(ColorRGB color);

        // Getter functions
        float3D getAmbient() const { return ambient; }
        float3D getDiffuse() const { return diffuse; }
        float3D getSpecular() const { return specular; }
        float getShininess() const { return shininess; }
        float getReflectivity() const { return reflectivity; }

        // Setter functions
        void setAmbient(const float3D& value) { ambient = value; }
        void setDiffuse(const float3D& value) { diffuse = value; }
        void setSpecular(const float3D& value) { specular = value; }
        void setShininess(float value) { shininess = value; }
        void setReflectivity(float value) { reflectivity = value; }

        // Convenience methods for setting individual components
        void setAmbient(float r, float g, float b) { ambient = {r, g, b}; }
        void setDiffuse(float r, float g, float b) { diffuse = {r, g, b}; }
        void setSpecular(float r, float g, float b) { specular = {r, g, b}; }

        // Classic predefined materials
    static AMaterials Glass() {
        return AMaterials(
            {0.1f, 0.1f, 0.1f},         // ambient (very low)
            {0.1f, 0.1f, 0.1f},         // diffuse (transparent)
            {0.9f, 0.9f, 0.9f},         // specular (high reflectivity)
            128.0f,                      // shininess (very sharp highlights)
            0.8f                         // reflectivity (highly reflective)
        );
    }

    static AMaterials Metal() {
        return AMaterials(
            {0.25f, 0.25f, 0.25f},      // ambient
            {0.4f, 0.4f, 0.4f},         // diffuse (silver-gray)
            {0.774f, 0.774f, 0.774f},   // specular (high reflectivity)
            76.8f,                       // shininess (sharp highlights)
            0.7f                         // reflectivity (very reflective)
        );
    }

    static AMaterials Plastic() {
        return AMaterials(
            {0.1f, 0.1f, 0.1f},         // ambient
            {0.55f, 0.55f, 0.55f},      // diffuse
            {0.7f, 0.7f, 0.7f},         // specular (medium reflectivity)
            32.0f,                       // shininess (moderate highlights)
            0.3f                         // reflectivity (low reflectivity)
        );
    }

    static AMaterials Rubber() {
        return AMaterials(
            {0.02f, 0.02f, 0.02f},      // ambient
            {0.5f, 0.5f, 0.5f},         // diffuse
            {0.1f, 0.1f, 0.1f},         // specular (low reflectivity)
            10.0f,                       // shininess (diffuse highlights)
            0.1f                         // reflectivity (very low reflectivity)
        );
    }

    static AMaterials Ceramic() {
        return AMaterials(
            {0.2f, 0.2f, 0.2f},         // ambient
            {0.8f, 0.8f, 0.8f},         // diffuse (bright)
            {0.5f, 0.5f, 0.5f},         // specular (medium reflectivity)
            76.8f,                       // shininess (sharp highlights)
            0.5f                         // reflectivity (medium reflectivity)
        );
    }

    static AMaterials Default() {
        return AMaterials(
            {0.6f, 0.6f, 0.6f},
            {0.8f, 0.8f, 0.8f},
            {0.5f, 0.9f, 0.5f},
            76.0f,
            0.0f
        );
    }
};

#endif
