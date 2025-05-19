/*
** EPITECH PROJECT, 2025
** Untitled (Workspace)
** File description:
** Parsing
*/

#pragma once
#include "Include.hpp"
#include "Point3D.hpp"
#include "Vector3D.hpp"
#include "Camera.hpp"
#include "Sphere.hpp"
#include "InfiniteCylinder.hpp"
#include "Cylinder.hpp"
#include "Plane.hpp"
#include "Cone.hpp"
#include "RectangleFroms.hpp"
#include "Torch.hpp"
#include "InfiniteCone.hpp"
#include "AMaterials.hpp"
#include "TriangularPrism.hpp"
#include "SierpinskiPyramid.hpp"
#include <libconfig.h++>

class Parsing
{
    public:
        Parsing(std::string filename);
        ~Parsing();
        int openfile();

        int parseCamera(const libconfig::Setting &camera);
        int parseMaterials(const libconfig::Setting &materials);
        int parsePrimitives(const libconfig::Setting &primitives);
        int parseLights(const libconfig::Setting &lights);
        std::size_t getWinHeight();
        std::size_t getWinWidth();
        RayTracer::Camera getCam() const;
        std::vector<RayTracer::Sphere> getSpheres() const;
        std::vector<RayTracer::SierpinskiPyramid> getSierpinskiPyramids() const;
        std::vector<RayTracer::Plane> getPlanes() const;
        std::vector<RayTracer::RectangleFroms> getRectangleFroms() const;
        std::vector<RayTracer::Cone> getCones() const;
        std::vector<RayTracer::TriangularPrism> getTriangularPrisms() const;
        std::vector<RayTracer::InfiniteCone> getInfiniteCones() const;
        std::vector<RayTracer::InfiniteCylinder> getInfiniteCylinders() const;
        std::vector<Torch> getLightPoints() const;
        std::vector<RayTracer::Cylinder> getCylinders() const;
        AMaterials getMaterial(std::string material) const;

        class Error : public std::exception {
            public:
                Error(std::string errorMsg);
                ~Error() noexcept = default;
                void setError(std::string errorMsg);
                virtual const char *what() const noexcept override;
            private:
                std::string _errorMsg;
        };

    protected:
    private:
        std::size_t _winHeight;
        std::size_t _winWidth;
        RayTracer::Camera _cam;
        std::vector<RayTracer::Cylinder> _cylinders;
        std::string _filename;
        std::map<std::string, AMaterials> _materials;
        std::vector<RayTracer::Sphere> _spheres;
        std::vector<RayTracer::Plane> _planes;
        std::vector<RayTracer::InfiniteCone> _infiniteCones;
        std::vector<RayTracer::Cone> _cones;
        std::vector<RayTracer::SierpinskiPyramid> _sierpinskiPyramids;
        std::vector<RayTracer::RectangleFroms> _rectangles;
        std::vector<RayTracer::InfiniteCylinder> _infiniteCylinders;
        std::vector<RayTracer::TriangularPrism> _triangularPrisms;
        std::vector<Torch> _lightPoints;
        
};
