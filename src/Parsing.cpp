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

AMaterials Parsing::getMaterial(std::string material) const
{
    std::transform(material.begin(), material.end(), material.begin(),
        [](unsigned char c) { return std::tolower(c); });
    if (_materials.find(material) != _materials.end())
        return _materials.at(material);
    else {
        return AMaterials::Default();
    }
}

int Parsing::parseCamera(const libconfig::Setting &camera)
{
    try {
        int width, height;
        const libconfig::Setting &resolution = camera["resolution"];
        resolution.lookupValue("width", width);
        resolution.lookupValue("height", height);

        double posX, posY, posZ;
        const libconfig::Setting &position = camera["position"];
        position.lookupValue("x", posX);
        position.lookupValue("y", posY);
        position.lookupValue("z", posZ);

        double rotX, rotY, rotZ;
        const libconfig::Setting &rotation = camera["rotation"];
        rotation.lookupValue("x", rotX);
        rotation.lookupValue("y", rotY);
        rotation.lookupValue("z", rotZ);

        double fieldOfView;
        camera.lookupValue("fieldOfView", fieldOfView);

        _cam = RayTracer::Camera(math::Point3D(posX, posY, posZ),
            Rectangle3D(math::Point3D(-1, -1, -1),
                math::Vector3D((2.0f * width / 1000.0f), 0, 0),
                math::Vector3D(0, (2.0f * height / 1000.0f), 0)));
        _winHeight = height;
        _winWidth = width;

    } catch (const libconfig::SettingNotFoundException &nfex) {
        std::cerr << "No 'camera' setting in configuration file." << std::endl;
    }
    return 0;
}

int Parsing::parsePrimitives(const libconfig::Setting &primitives)
{
    try {
        if (primitives.exists("spheres")) {
            const libconfig::Setting &spheres = primitives["spheres"];
            for (int i = 0; i < spheres.getLength(); ++i) {
                const libconfig::Setting &sphere = spheres[i];

                double posX, posY, posZ, radius;
                int colorR, colorG, colorB;
                std::string material;
                std::string filePathText = "none";

                sphere.lookupValue("material", material);
                sphere.lookupValue("texture", filePathText);

                sphere.lookupValue("x", posX);
                sphere.lookupValue("y", posY);
                sphere.lookupValue("z", posZ);
                sphere.lookupValue("r", radius);

                const libconfig::Setting &color = sphere["color"];
                color.lookupValue("r", colorR);
                color.lookupValue("g", colorG);
                color.lookupValue("b", colorB);

                this->_spheres.push_back(RayTracer::Sphere(
                    math::Point3D(posX, posY, posZ), radius));
                this->_spheres.back().setColor(
                    Color(ColorRGB(colorR, colorG, colorB)));
                this->_spheres.back().setMaterial(this->getMaterial(material));
                this->_spheres.back().getMaterial().setColor(
                    ColorRGB(colorR, colorG, colorB));
                if (filePathText != "none") {
                    Texture texture(filePathText);
                    this->_spheres.back().setTexture(&texture);
                }
            }
        }

        if (primitives.exists("planes")) {
            const libconfig::Setting &planes = primitives["planes"];
            for (int i = 0; i < planes.getLength(); i++) {
                const libconfig::Setting &plane = planes[i];

                double norX, norY, norZ, posX, posY, posZ;
                int colorR, colorG, colorB;
                std::string material;

                plane.lookupValue("material", material);

                const libconfig::Setting &color = plane["color"];
                color.lookupValue("r", colorR);
                color.lookupValue("g", colorG);
                color.lookupValue("b", colorB);

                const libconfig::Setting &position = plane["position"];
                position.lookupValue("x", posX);
                position.lookupValue("y", posY);
                position.lookupValue("z", posZ);

                const libconfig::Setting &axis = plane["axis"];
                axis.lookupValue("x", norX);
                axis.lookupValue("y", norY);
                axis.lookupValue("z", norZ);

                this->_planes.push_back(
                    RayTracer::Plane(math::Point3D(posX, posY, posZ),
                        math::Vector3D(norX, norY, norZ)));
                this->_planes.back().setColor(
                    Color(ColorRGB(colorR, colorG, colorB)));
                this->_planes.back().setMaterial(this->getMaterial(material));
                this->_planes.back().getMaterial().setColor(
                    ColorRGB(colorR, colorG, colorB));
            }
        }

        if (primitives.exists("cylinders")) {
            const libconfig::Setting &cylinders = primitives["cylinders"];
            for (int i = 0; i < cylinders.getLength(); i++) {
                const libconfig::Setting &cylinder = cylinders[i];

                double centerX, centerY, centerZ;
                const libconfig::Setting &center = cylinder["center"];
                center.lookupValue("x", centerX);
                center.lookupValue("y", centerY);
                center.lookupValue("z", centerZ);

                double axisX, axisY, axisZ;
                const libconfig::Setting &axis = cylinder["axis"];
                axis.lookupValue("x", axisX);
                axis.lookupValue("y", axisY);
                axis.lookupValue("z", axisZ);

                double radius, height;
                cylinder.lookupValue("radius", radius);
                cylinder.lookupValue("height", height);

                int colorR, colorG, colorB;
                const libconfig::Setting &color = cylinder["color"];
                color.lookupValue("r", colorR);
                color.lookupValue("g", colorG);
                color.lookupValue("b", colorB);

                std::string material;
                cylinder.lookupValue("material", material);

                this->_cylinders.push_back(RayTracer::Cylinder(
                    math::Point3D(centerX, centerY, centerZ),
                    math::Vector3D(axisX, axisY, axisZ), radius, height));
                this->_cylinders.back().setColor(
                    Color(ColorRGB(colorR, colorG, colorB)));
                this->_cylinders.back().setMaterial(
                    this->getMaterial(material));
                this->_cylinders.back().getMaterial().setColor(
                    ColorRGB(colorR, colorG, colorB));
            }
        }

        if (primitives.exists("cones")) {
            const libconfig::Setting &cones = primitives["cones"];
            for (int i = 0; i < cones.getLength(); i++) {
                const libconfig::Setting &cone = cones[i];

                double apexX, apexY, apexZ;
                double axisX, axisY, axisZ;
                double angle, height;
                int colorR, colorG, colorB;
                std::string material;

                cone.lookupValue("material", material);

                cone.lookupValue("apex_x", apexX);
                cone.lookupValue("apex_y", apexY);
                cone.lookupValue("apex_z", apexZ);

                const libconfig::Setting &axis = cone["axis"];
                axis.lookupValue("x", axisX);
                axis.lookupValue("y", axisY);
                axis.lookupValue("z", axisZ);

                cone.lookupValue("angle", angle);
                cone.lookupValue("height", height);

                // Récupérer la couleur
                const libconfig::Setting &color = cone["color"];
                color.lookupValue("r", colorR);
                color.lookupValue("g", colorG);
                color.lookupValue("b", colorB);

                this->_cones.push_back(
                    RayTracer::Cone(math::Point3D(apexX, apexY, apexZ),
                        math::Vector3D(axisX, axisY, axisZ), angle, height));
                this->_cones.back().setColor(
                    Color(ColorRGB(colorR, colorG, colorB)));
                this->_cones.back().setMaterial(this->getMaterial(material));
                this->_cones.back().getMaterial().setColor(
                    ColorRGB(colorR, colorG, colorB));
            }
        }
        if (primitives.exists("triangular_prisms")) {
            const libconfig::Setting &triangularPrisms =
                primitives["triangular_prisms"];
            for (int i = 0; i < triangularPrisms.getLength(); i++) {
                const libconfig::Setting &prism = triangularPrisms[i];

                double centerX, centerY, centerZ;
                const libconfig::Setting &center = prism["center"];
                center.lookupValue("x", centerX);
                center.lookupValue("y", centerY);
                center.lookupValue("z", centerZ);

                double sizeX, sizeY, sizeZ;
                const libconfig::Setting &size = prism["size"];
                size.lookupValue("x", sizeX);
                size.lookupValue("y", sizeY);
                size.lookupValue("z", sizeZ);

                double rotX, rotY, rotZ;
                const libconfig::Setting &rotation = prism["rotation"];
                rotation.lookupValue("x", rotX);
                rotation.lookupValue("y", rotY);
                rotation.lookupValue("z", rotZ);

                int colorR, colorG, colorB;
                const libconfig::Setting &color = prism["color"];
                color.lookupValue("r", colorR);
                color.lookupValue("g", colorG);
                color.lookupValue("b", colorB);

                std::string material;
                prism.lookupValue("material", material);

                this->_triangularPrisms.push_back(RayTracer::TriangularPrism(
                    math::Point3D(centerX, centerY, centerZ),
                    math::Vector3D(sizeX, sizeY, sizeZ),
                    math::Vector3D(rotX, rotY, rotZ)));
                this->_triangularPrisms.back().setColor(
                    Color(ColorRGB(colorR, colorG, colorB)));
                this->_triangularPrisms.back().setMaterial(
                    this->getMaterial(material));
                this->_triangularPrisms.back().getMaterial().setColor(
                    ColorRGB(colorR, colorG, colorB));
            }
        }
        if (primitives.exists("infinite_cones")) {
            const libconfig::Setting &infiniteCones =
                primitives["infinite_cones"];
            for (int i = 0; i < infiniteCones.getLength(); i++) {
                const libconfig::Setting &cone = infiniteCones[i];

                double apexX, apexY, apexZ;
                double axisX, axisY, axisZ;
                double angle;
                int colorR, colorG, colorB;
                std::string material;

                cone.lookupValue("material", material);

                cone.lookupValue("apex_x", apexX);
                cone.lookupValue("apex_y", apexY);
                cone.lookupValue("apex_z", apexZ);

                const libconfig::Setting &axis = cone["axis"];
                axis.lookupValue("x", axisX);
                axis.lookupValue("y", axisY);
                axis.lookupValue("z", axisZ);

                cone.lookupValue("angle", angle);

                const libconfig::Setting &color = cone["color"];
                color.lookupValue("r", colorR);
                color.lookupValue("g", colorG);
                color.lookupValue("b", colorB);

                this->_infiniteCones.push_back(
                    RayTracer::InfiniteCone(math::Point3D(apexX, apexY, apexZ),
                        math::Vector3D(axisX, axisY, axisZ), angle));
                this->_infiniteCones.back().setColor(
                    Color(ColorRGB(colorR, colorG, colorB)));
                this->_infiniteCones.back().setMaterial(
                    this->getMaterial(material));
                this->_infiniteCones.back().getMaterial().setColor(
                    ColorRGB(colorR, colorG, colorB));
            }
        }
        if (primitives.exists("infinite_cylinders")) {
            const libconfig::Setting &infiniteCylinders =
                primitives["infinite_cylinders"];
            for (int i = 0; i < infiniteCylinders.getLength(); i++) {
                const libconfig::Setting &cylinder = infiniteCylinders[i];

                double centerX, centerY, centerZ;
                double axisX, axisY, axisZ;
                double radius;
                int colorR, colorG, colorB;
                std::string material;

                cylinder.lookupValue("material", material);

                cylinder.lookupValue("center_x", centerX);
                cylinder.lookupValue("center_y", centerY);
                cylinder.lookupValue("center_z", centerZ);

                const libconfig::Setting &axis = cylinder["axis"];
                axis.lookupValue("x", axisX);
                axis.lookupValue("y", axisY);
                axis.lookupValue("z", axisZ);

                cylinder.lookupValue("radius", radius);

                const libconfig::Setting &color = cylinder["color"];
                color.lookupValue("r", colorR);
                color.lookupValue("g", colorG);
                color.lookupValue("b", colorB);

                this->_infiniteCylinders.push_back(RayTracer::InfiniteCylinder(
                    math::Point3D(centerX, centerY, centerZ),
                    math::Vector3D(axisX, axisY, axisZ), radius));
                this->_infiniteCylinders.back().setColor(
                    Color(ColorRGB(colorR, colorG, colorB)));
                this->_infiniteCylinders.back().setMaterial(
                    this->getMaterial(material));
                this->_infiniteCylinders.back().getMaterial().setColor(
                    ColorRGB(colorR, colorG, colorB));
            }
        }
        if (primitives.exists("sierpinski_pyramids")) {
            const libconfig::Setting &sierpinskiPyramids =
                primitives["sierpinski_pyramids"];
            for (int i = 0; i < sierpinskiPyramids.getLength(); i++) {
                const libconfig::Setting &pyramid = sierpinskiPyramids[i];

                double centerX, centerY, centerZ;
                const libconfig::Setting &center = pyramid["center"];
                center.lookupValue("x", centerX);
                center.lookupValue("y", centerY);
                center.lookupValue("z", centerZ);

                double size;
                pyramid.lookupValue("size", size);

                int recursionDepth;
                pyramid.lookupValue("recursion_depth", recursionDepth);

                double rotX, rotY, rotZ;
                const libconfig::Setting &rotation = pyramid["rotation"];
                rotation.lookupValue("x", rotX);
                rotation.lookupValue("y", rotY);
                rotation.lookupValue("z", rotZ);

                int colorR, colorG, colorB;
                const libconfig::Setting &color = pyramid["color"];
                color.lookupValue("r", colorR);
                color.lookupValue("g", colorG);
                color.lookupValue("b", colorB);

                std::string material;
                pyramid.lookupValue("material", material);

                this->_sierpinskiPyramids.push_back(
                    RayTracer::SierpinskiPyramid(
                        math::Point3D(centerX, centerY, centerZ), size,
                        recursionDepth, math::Vector3D(rotX, rotY, rotZ)));
                this->_sierpinskiPyramids.back().setColor(
                    Color(ColorRGB(colorR, colorG, colorB)));
                this->_sierpinskiPyramids.back().setMaterial(
                    this->getMaterial(material));
                this->_sierpinskiPyramids.back().getMaterial().setColor(
                    ColorRGB(colorR, colorG, colorB));
            }
        }
        if (primitives.exists("rectangles")) {
            const libconfig::Setting &rectangles = primitives["rectangles"];
            for (int i = 0; i < rectangles.getLength(); i++) {
                const libconfig::Setting &rectangle = rectangles[i];

                double centerX, centerY, centerZ;
                const libconfig::Setting &center = rectangle["center"];
                center.lookupValue("x", centerX);
                center.lookupValue("y", centerY);
                center.lookupValue("z", centerZ);

                double sizeX, sizeY, sizeZ;
                const libconfig::Setting &size = rectangle["size"];
                size.lookupValue("x", sizeX);
                size.lookupValue("y", sizeY);
                size.lookupValue("z", sizeZ);

                double rotX, rotY, rotZ;
                const libconfig::Setting &rotation = rectangle["rotation"];
                rotation.lookupValue("x", rotX);
                rotation.lookupValue("y", rotY);
                rotation.lookupValue("z", rotZ);

                int colorR, colorG, colorB;
                const libconfig::Setting &color = rectangle["color"];
                color.lookupValue("r", colorR);
                color.lookupValue("g", colorG);
                color.lookupValue("b", colorB);

                std::string material;
                rectangle.lookupValue("material", material);

                this->_rectangles.push_back(RayTracer::RectangleFroms(
                    math::Point3D(centerX, centerY, centerZ),
                    math::Vector3D(sizeX, sizeY, sizeZ),
                    math::Vector3D(rotX, rotY, rotZ)));
                this->_rectangles.back().setColor(
                    Color(ColorRGB(colorR, colorG, colorB)));
                this->_rectangles.back().setMaterial(
                    this->getMaterial(material));
                this->_rectangles.back().getMaterial().setColor(
                    ColorRGB(colorR, colorG, colorB));
            }
        }

    } catch (const libconfig::SettingNotFoundException &nfex) {
        std::cerr << "Error in 'primitives' setting in configuration file: "
                  << nfex.what() << std::endl;
    }
    return 0;
}

int Parsing::parseLights(const libconfig::Setting &lights)
{
    try {
        const libconfig::Setting &points = lights["point"];
        for (int i = 0; i < points.getLength(); ++i) {
            const libconfig::Setting &point = points[i];

            double posX, posY, posZ;
            const libconfig::Setting &position = point["position"];
            position.lookupValue("x", posX);
            position.lookupValue("y", posY);
            position.lookupValue("z", posZ);

            int colorR, colorG, colorB;
            const libconfig::Setting &color = point["color"];
            color.lookupValue("r", colorR);
            color.lookupValue("g", colorG);
            color.lookupValue("b", colorB);

            double intensity;
            point.lookupValue("intensity", intensity);

            this->_lightPoints.push_back(
                Torch((math::Point3D(posX, posY, posZ)),
                    Color(ColorRGB(colorR, colorG, colorB)), intensity));
            double ambient, diffuse;
            lights.lookupValue("ambient", ambient);
            lights.lookupValue("diffuse", diffuse);
            this->_lightPoints.back().setAmbient(ambient);
            this->_lightPoints.back().setDiffuse(diffuse);
        }

    } catch (const libconfig::SettingNotFoundException &nfex) {
        std::cerr << "Lights setting invalid in configuration file."
                  << std::endl;
    }
    return 0;
}

int Parsing::parseMaterials(const libconfig::Setting &materials)
{
    try {
        const libconfig::Setting &all = materials["all"];
        for (int i = 0; i < all.getLength(); ++i) {
            const libconfig::Setting &mat = all[i];

            std::string name;
            mat.lookupValue("name", name);
            const libconfig::Setting &ambient = mat["ambient"];
            const libconfig::Setting &diffuse = mat["diffuse"];
            const libconfig::Setting &specular = mat["specular"];

            double ambientR, ambientG, ambientB;
            ambient.lookupValue("r", ambientR);
            ambient.lookupValue("g", ambientG);
            ambient.lookupValue("b", ambientB);

            double diffuseR, diffuseG, diffuseB;
            diffuse.lookupValue("r", diffuseR);
            diffuse.lookupValue("g", diffuseG);
            diffuse.lookupValue("b", diffuseB);

            double specularR, specularG, specularB;
            specular.lookupValue("r", specularR);
            specular.lookupValue("g", specularG);
            specular.lookupValue("b", specularB);

            double shininess, reflectivity = 0.0, transparency = 0.0,
                              refractiveIndex = 1.0;
            mat.lookupValue("shininess", shininess);
            mat.lookupValue("reflection", reflectivity);
            mat.lookupValue("transparency", transparency);
            mat.lookupValue("refractive_index", refractiveIndex);

            AMaterials material(float3D(ambientR, ambientG, ambientB),
                float3D(diffuseR, diffuseG, diffuseB),
                float3D(specularR, specularG, specularB), shininess,
                reflectivity, transparency, refractiveIndex);

            _materials[name] = material;
        }

    } catch (const libconfig::SettingNotFoundException &nfex) {
        std::cerr << "Materials setting invalid in configuration file."
                  << std::endl;
    }
    return 0;
}

int Parsing::openfile()
{
    libconfig::Config cfg;

    try {
        cfg.readFile(_filename.c_str());
    } catch (const libconfig::ParseException &pex) {
        std::cerr << "Parse error at " << pex.getFile() << ":" << pex.getLine()
                  << " - " << pex.getError() << std::endl;
        return EXIT_FAILURE;
    }

    this->parseCamera(cfg.lookup("camera"));
    this->parseMaterials(cfg.lookup("materials"));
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

std::vector<RayTracer::Cone> Parsing::getCones() const
{
    return this->_cones;
}

std::vector<RayTracer::RectangleFroms> Parsing::getRectangleFroms() const
{
    return this->_rectangles;
}

std::vector<Torch> Parsing::getLightPoints() const
{
    return this->_lightPoints;
}

std::size_t Parsing::getWinHeight()
{
    return this->_winHeight;
}

std::vector<RayTracer::InfiniteCylinder> Parsing::getInfiniteCylinders() const
{
    return this->_infiniteCylinders;
}

std::size_t Parsing::getWinWidth()
{
    return this->_winWidth;
}

std::vector<RayTracer::Cylinder> Parsing::getCylinders() const
{
    return this->_cylinders;
}

std::vector<RayTracer::InfiniteCone> Parsing::getInfiniteCones() const
{
    return this->_infiniteCones;
}

std::vector<RayTracer::SierpinskiPyramid>
Parsing::getSierpinskiPyramids() const
{
    return this->_sierpinskiPyramids;
}
std::vector<RayTracer::TriangularPrism> Parsing::getTriangularPrisms() const
{
    return this->_triangularPrisms;
}
