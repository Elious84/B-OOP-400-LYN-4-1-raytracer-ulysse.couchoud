/* ------------------------------------------------------------------------------------ *
 *                                                                                      *
 * EPITECH PROJECT - Wed, Apr, 2025                                                     *
 * Title           - B-OOP-400-LYN-4-1-raytracer-ulysse.couchoud                        *
 * Description     -                                                                    *
 *     IForms                                                                           *
 *                                                                                      *
 * ------------------------------------------------------------------------------------ *
 *                                                                                      *
 *       ▄▀▀█▄▄▄▄  ▄▀▀▄▀▀▀▄  ▄▀▀█▀▄    ▄▀▀▀█▀▀▄  ▄▀▀█▄▄▄▄  ▄▀▄▄▄▄   ▄▀▀▄ ▄▄             *
 *      ▐  ▄▀   ▐ █   █   █ █   █  █  █    █  ▐ ▐  ▄▀   ▐ █ █    ▌ █  █   ▄▀            *
 *        █▄▄▄▄▄  ▐  █▀▀▀▀  ▐   █  ▐  ▐   █       █▄▄▄▄▄  ▐ █      ▐  █▄▄▄█             *
 *        █    ▌     █          █        █        █    ▌    █         █   █             *
 *       ▄▀▄▄▄▄    ▄▀        ▄▀▀▀▀▀▄   ▄▀        ▄▀▄▄▄▄    ▄▀▄▄▄▄▀   ▄▀  ▄▀             *
 *       █    ▐   █         █       █ █          █    ▐   █     ▐   █   █               *
 *       ▐        ▐         ▐       ▐ ▐          ▐        ▐         ▐   ▐               *
 *                                                                                      *
 * ------------------------------------------------------------------------------------ */

#ifndef INCLUDED_IFORMS_HPP
    #define INCLUDED_IFORMS_HPP

#include "Ray.hpp"
#include "AMaterials.hpp"
#include "Texture.hpp"

class IForms
{
    protected:
    public:
        virtual ~IForms() = default;
        virtual bool hits(RayTracer::Ray ray) = 0;
        virtual bool hitsVerif(RayTracer::Ray ray) = 0;
        virtual math::Vector3D getIncidence() = 0;
        virtual math::Point3D &getIntersection() = 0;
        virtual Color &getColor() = 0;
        virtual void setColor(Color color) = 0;
        virtual AMaterials &getMaterial() = 0;
        virtual void setMaterial(AMaterials material) = 0;
        virtual math::Point3D getPosition() = 0;
        virtual void setTexture(Texture* texture) = 0;
        virtual Texture* getTexture() = 0;
};

#endif

