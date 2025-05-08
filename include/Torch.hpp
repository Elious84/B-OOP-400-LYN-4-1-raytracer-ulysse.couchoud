/*
** EPITECH PROJECT, 2025
** Untitled (Workspace)
** File description:
** Light
*/

#include "ALight.hpp"

class Torch : public ALight
{
    public:
        Torch(math::Point3D origin);
        ~Torch();

        void setOrigin(math::Point3D ori);
        math::Point3D getOrigin();

        double intensity_level(math::Point3D &intersection, math::Vector3D incidance) override;
    protected:
    private:
        math::Point3D _origin;
};
