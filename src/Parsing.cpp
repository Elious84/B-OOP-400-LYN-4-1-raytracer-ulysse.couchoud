/*
** EPITECH PROJECT, 2025
** Untitled (Workspace)
** File description:
** Parsing
*/

#include "../include/Parsing.hpp"
#include <libconfig.h++>

Parsing::Parsing(std::string filename) : _filename(filename)
{
}

Parsing::~Parsing()
{
}

int Parsing::parseCamera(const libconfig::Setting &camera)
{
    try {
        // Camera resolution
        int width, height;
        const libconfig::Setting &resolution = camera["resolution"];
        resolution.lookupValue("width", width);
        resolution.lookupValue("height", height);

        // Camera position
        double posX, posY, posZ;
        const libconfig::Setting &position = camera["position"];
        position.lookupValue("x", posX);
        position.lookupValue("y", posY);
        position.lookupValue("z", posZ);

        // Camera rotation
        double rotX, rotY, rotZ;
        const libconfig::Setting &rotation = camera["rotation"];
        rotation.lookupValue("x", rotX);
        rotation.lookupValue("y", rotY);
        rotation.lookupValue("z", rotZ);

        // Camera FOV
        double fieldOfView;
        camera.lookupValue("fieldOfView", fieldOfView);

        _cam = RayTracer::Camera(math::Point3D(posX, posY, posZ),
                Rectangle3D(math::Point3D(-1, -1, -1), math::Vector3D((2.0f * width / 1000.0f), 0, 0), math::Vector3D(0, (2.0f * height / 1000.0f), 0)));
        _winHeight = height;
        _winWidth = width;

    } catch(const libconfig::SettingNotFoundException &nfex) {
        std::cerr << "No 'camera' setting in configuration file." << std::endl;
    }
    return 0;
}

int Parsing::parsePrimitives(const libconfig::Setting &primitives)
{
    try {
        const libconfig::Setting &spheres = primitives["spheres"];
        //std::cout << spheres.getLength() << std::endl;
        for (int i = 0; i < spheres.getLength(); ++i) {
            // Spheres
            const libconfig::Setting &sphere = spheres[i];

            double posX, posY, posZ, radius;
            int colorR, colorG, colorB;

            sphere.lookupValue("x", posX);
            sphere.lookupValue("y", posY);
            sphere.lookupValue("z", posZ);
            sphere.lookupValue("r", radius);

            const libconfig::Setting &color = sphere["color"];
            color.lookupValue("r", colorR);
            color.lookupValue("g", colorG);
            color.lookupValue("b", colorB);

            this->_spheres.push_back(RayTracer::Sphere(math::Point3D(posX, posY, posZ), radius));
            this->_spheres.back().setColor(Color(ColorRGB(colorR, colorG, colorB)));
            this->_spheres.back().setMaterial(AMaterials::Ceramic());
            this->_spheres.back().getMaterial().setColor(ColorRGB(colorR, colorG, colorB));
        }

        // Planes
        const libconfig::Setting &planes = primitives["planes"];
        for (int i = 0; i < planes.getLength(); i++){
            const libconfig::Setting &plane = planes[i];

            double norX, norY, norZ, pos;
            int colorR, colorG, colorB;

            const libconfig::Setting &color = plane["color"];
            plane.lookupValue("position", pos);
            color.lookupValue("r", colorR);
            color.lookupValue("g", colorG);
            color.lookupValue("b", colorB);

            const libconfig::Setting &axis = plane["axis"];
            axis.lookupValue("x", norX);
            axis.lookupValue("y", norY);
            axis.lookupValue("z", norZ);

            // std::cout << norX << std::endl;
            // std::cout << norY << std::endl;
            // std::cout << norZ << std::endl;
            // std::cout << pos << std::endl;

            this->_planes.push_back(RayTracer::Plane(pos, math::Vector3D(norX, norY, norZ)));
            this->_planes.back().setColor(Color(ColorRGB(colorR, colorG, colorB)));
            this->_planes.back().setMaterial(AMaterials::Ceramic());
            this->_planes.back().getMaterial().setColor(ColorRGB(colorR, colorG, colorB));
        }

    } catch(const libconfig::SettingNotFoundException &nfex) {
        std::cerr << "No 'primitives' setting in configuration file." << std::endl;
    }
    return 0;
}

int Parsing::parseLights(const libconfig::Setting &lights)
{
    try {
        const libconfig::Setting &points = lights["point"];
        for (int i = 0; i < points.getLength(); ++i) {
            // Spheres
            const libconfig::Setting &point = points[i];

            double posX, posY, posZ;

            point.lookupValue("x", posX);
            point.lookupValue("y", posY);
            point.lookupValue("z", posZ);

            this->_lightPoints.push_back((math::Point3D(posX, posY, posZ)));
        }

    } catch(const libconfig::SettingNotFoundException &nfex) {
        std::cerr << "Lights setting invalid in configuration file." << std::endl;
    }
    return 0;
}

int Parsing::openfile()
{
    libconfig::Config cfg;

    try{
        cfg.readFile(_filename.c_str());
    } catch(const libconfig::ParseException &pex) {
        std::cerr << "Parse error at " << pex.getFile() << ":" << pex.getLine()
            << " - " << pex.getError() << std::endl;
        return EXIT_FAILURE;
    }

    this->parseCamera(cfg.lookup("camera"));
    this->parsePrimitives(cfg.lookup("primitives"));
    this->parseLights(cfg.lookup("lights"));
    return 0;
}

RayTracer::Camera Parsing::getCam() const
{
    return this->_cam;
}

std::vector<RayTracer::Sphere> Parsing::getSpheres() const
{
    return this->_spheres;
}

std::vector<RayTracer::Plane> Parsing::getPlanes() const
{
    return this->_planes;
}

std::vector<Torch> Parsing::getLightPoints() const
{
    return this->_lightPoints;
}

std::size_t Parsing::getWinHeight()
{
    return this->_winHeight;
}

std::size_t Parsing::getWinWidth()
{
    return this->_winWidth;
}
