/* ------------------------------------------------------------------------------------ *
 *                                                                                      *
 * EPITECH PROJECT - Wed, Apr, 2025                                                     *
 * Title           - B-OOP-400-LYN-4-1-raytracer-ulysse.couchoud                        *
 * Description     -                                                                    *
 *     AForms                                                                           *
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

#ifndef INCLUDED_AFORMS_HPP
    #define INCLUDED_AFORMS_HPP

#include "IForms.hpp"
#include "Color.hpp"

class AForms : public IForms
{
    private:
    protected:
        math::Point3D intersection;
        Color color;
    public:
        AForms();
        ~AForms() = default;
        virtual bool hits(RayTracer::Ray ray) = 0;
        virtual bool hitsVerif(RayTracer::Ray ray) = 0;
        virtual math::Vector3D getIncidence() = 0;
        math::Point3D &getIntersection();
        Color getColor();
        void setColor(Color col);
};

#endif
