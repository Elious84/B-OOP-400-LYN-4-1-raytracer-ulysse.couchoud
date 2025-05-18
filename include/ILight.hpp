/* ------------------------------------------------------------------------------------ *
 *                                                                                      *
 * EPITECH PROJECT - Thu, Apr, 2025                                                     *
 * Title           - B-OOP-400-LYN-4-1-raytracer-ulysse.couchoud                        *
 * Description     -                                                                    *
 *     ILight                                                                           *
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

#ifndef INCLUDED_ILIGHT_HPP
#define INCLUDED_ILIGHT_HPP

#include "Point3D.hpp"
#include "Vector3D.hpp"
#include "Color.hpp"
#include "AMaterials.hpp"

class ILight {
public:
    virtual ~ILight() = default;

    virtual double intensity_level(math::Point3D &intersection, math::Vector3D incidence) = 0;

    virtual Color calculatePhong(const math::Point3D& intersection,
                                const math::Vector3D& normal,
                                const math::Vector3D& viewDir,
                                const AMaterials& material,
                                const Color &surfaceAlbedo) = 0;
};

#endif
