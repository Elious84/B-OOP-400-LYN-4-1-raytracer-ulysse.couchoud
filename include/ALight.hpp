/* ------------------------------------------------------------------------------------ *
 *                                                                                      *
 * EPITECH PROJECT - Thu, Apr, 2025                                                     *
 * Title           - B-OOP-400-LYN-4-1-raytracer-ulysse.couchoud                        *
 * Description     -                                                                    *
 *     ALight                                                                           *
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

#ifndef INCLUDED_ALIGHT_HPP
#define INCLUDED_ALIGHT_HPP

#include "ILight.hpp"
#include "Point3D.hpp"
#include "Vector3D.hpp"
#include "AMaterials.hpp"

class ALight : public ILight {
    protected:
        math::Point3D position;
        Color color;
        double intensity;
        float ambient;
        float diffuse;

    public:
        ALight(math::Point3D position = math::Point3D(0, 0, 0),
               Color color = Color(ColorRGB(255, 255, 255)),
               double intensity = 1.0);
        virtual ~ALight() = default;

        // Setters
        void setPosition(const math::Point3D& pos);
        void setColor(const Color& col);
        void setIntensity(double intens);
        void setAmbient(float amb);
        void setDiffuse(float diff);

        // Getters
        math::Point3D getPosition() const;
        Color getColor() const;
        double getIntensity() const;
        float getAmbient() const;
        float getDiffuse() const;

        // Add the missing method
        virtual double intensity_level(math::Point3D &intersection, math::Vector3D incidence) override = 0;

        virtual Color calculatePhong(const math::Point3D& intersection,
                                     const math::Vector3D& normal,
                                     const math::Vector3D& viewDir,
                                     const AMaterials& material) override;
};

#endif
