/*
** EPITECH PROJECT, 2025
** Untitled (Workspace)
** File description:
** Main
*/

#include "../include/Camera.hpp"
#include "../include/Cone.hpp"
#include "../include/SierpinskiPyramid.hpp"
#include "../include/Include.hpp"
#include "../include/InfiniteCone.hpp"
#include "../include/InfiniteCylinder.hpp"
#include "../include/Parsing.hpp"
#include "../include/Plane.hpp"
#include "../include/Point3D.hpp"
#include "../include/Ray.hpp"
#include "../include/RectangleFroms.hpp"
#include "../include/Sphere.hpp"
#include "../include/Torch.hpp"
#include "../include/TriangularPrism.hpp"
#include "../include/Vector3D.hpp"

void printHelp()
{
    std::cout << "USAGE: ./raytracor <SCENE_FILE>" << std::endl;
    std::cout << "  SCENE_FILE: scene configuration" << std::endl;
}

void write_color(math::Vector3D color)
{
    int r = static_cast<int>(color.x);
    int g = static_cast<int>(color.y);
    int b = static_cast<int>(color.z);

    std::cout << r << " " << g << " " << b << std::endl;
}

math::Vector3D normalize(const math::Vector3D &v)
{
    double length = std::sqrt(v.dot(v));
    return v / length;
}

math::Vector3D refract(const math::Vector3D &incident,
    const math::Vector3D &normal, float eta)
{
    float cosI = -incident.dot(normal);
    float sinT2 = eta * eta * (1.0f - cosI * cosI);
    if (sinT2 > 1.0f) {
        return math::Vector3D(0, 0, 0);
    }
    float cosT = sqrt(1.0f - sinT2);
    return incident * eta + normal * (eta * cosI - cosT);
}

float fresnel(float cosI, float etaI, float etaT)
{
    float r0 =
        ((etaI - etaT) / (etaI + etaT)) * ((etaI - etaT) / (etaI + etaT));
    return r0 + (1.0f - r0) * std::pow(1.0f - cosI, 5);
}

math::Vector3D traceRay(RayTracer::Ray ray, std::vector<IForms *> forms,
    math::Point3D cam_org, std::vector<Torch> lights, int depth = 0,
    int maxDepth = 3)
{
    if (depth >= maxDepth) {
        return math::Vector3D(0, 0, 0);
    }
    IForms *hitForm = nullptr;
    double closestDistance = INFINITY;
    math::Point3D closestIntersection;
    for (auto form : forms) {
        if (form->hits(ray)) {
            math::Point3D hitPoint = form->getIntersection();
            double distance = (hitPoint - ray.origin).length();
            if (distance < closestDistance) {
                closestDistance = distance;
                hitForm = form;
                closestIntersection = hitPoint;
            }
        }
    }
    if (hitForm == nullptr) {
        return math::Vector3D(100, 120, 255);
    }
    math::Vector3D normal = hitForm->getIncidence();
    normal = normal * (1.0 / normal.length());
    math::Vector3D viewDir = closestIntersection - cam_org;
    viewDir = viewDir * (1.0 / viewDir.length());
    bool inShadow = false;
    for (auto light : lights) {
        math::Vector3D lightDir = light.getOrigin() - closestIntersection;
        double distanceToLight = lightDir.length();
        lightDir = lightDir * (1.0 / distanceToLight);
        RayTracer::Ray shadowRay(closestIntersection + lightDir * 0.001,
            lightDir);

        for (auto form : forms) {
            if (form != hitForm && form->hits(shadowRay)) {
                math::Point3D hitPoint = form->getIntersection();
                double hitDistance = (hitPoint - shadowRay.origin).length();
                if (hitDistance < distanceToLight) {
                    inShadow = true;
                    break;
                }
            }
        }
        if (inShadow)
            break;
    }
    Color finalColor;
    if (inShadow) {
        finalColor = Color(hitForm->getColor()._color) * 0.1;
    } else {
        finalColor = lights[0].calculatePhong(closestIntersection, normal,
            viewDir, hitForm->getMaterial(), closestIntersection.col);
    }
    float reflectivity = hitForm->getMaterial().getReflectivity();
    if (reflectivity > 0 && depth < maxDepth) {
        math::Vector3D reflectionDir =
            normal * (2 * normal.dot(ray.direction * -1)) + ray.direction;
        reflectionDir = reflectionDir.normalize();
        RayTracer::Ray reflectionRay(
            closestIntersection + reflectionDir * 0.001, reflectionDir);
        math::Vector3D reflectionColor = traceRay(reflectionRay, forms,
            cam_org, lights, depth + 1, maxDepth);
        float3D originalColor = float3D(finalColor._color._r / 255.0f,
            finalColor._color._g / 255.0f, finalColor._color._b / 255.0f);
        float3D reflColor = float3D(reflectionColor.x / 255.0f,
            reflectionColor.y / 255.0f, reflectionColor.z / 255.0f);
        float3D blendedColor =
            originalColor * (1.0f - reflectivity) + reflColor * reflectivity;
        finalColor = Color(ColorRGB(Color::rogn(blendedColor.r * 255),
            Color::rogn(blendedColor.g * 255),
            Color::rogn(blendedColor.b * 255)));
    }

    float transparency = hitForm->getMaterial().getTransparency();
    if (transparency > 0 && depth < maxDepth) {
        float refrIndex = hitForm->getMaterial().getRefractiveIndex();
        float eta = 1.0f / refrIndex;
        bool entering = ray.direction.dot(normal) < 0;
        math::Vector3D adjustedNormal = entering ? normal : normal * -1.0;
        eta = entering ? eta : refrIndex;
        math::Vector3D refractionDir =
            refract(ray.direction, adjustedNormal, eta);
        if (refractionDir.length() > 0) {
            refractionDir = refractionDir.normalize();
            RayTracer::Ray refractionRay(
                closestIntersection + refractionDir * 0.001, refractionDir);
            math::Vector3D refractionColor = traceRay(refractionRay, forms,
                cam_org, lights, depth + 1, maxDepth);
            float3D refractColor = float3D(refractionColor.x / 255.0f,
                refractionColor.y / 255.0f, refractionColor.z / 255.0f);
            float3D origColor = float3D(finalColor._color._r / 255.0f,
                finalColor._color._g / 255.0f, finalColor._color._b / 255.0f);
            float3D blendedColor = origColor * (1.0f - transparency)
                + refractColor * transparency;
            finalColor = Color(ColorRGB(Color::rogn(blendedColor.r * 255),
                Color::rogn(blendedColor.g * 255),
                Color::rogn(blendedColor.b * 255)));
        }
    }

    return math::Vector3D(finalColor._color._r, finalColor._color._g,
        finalColor._color._b);
}

int main(int argc, char **argv)
{
    if (argc != 2) {
        printHelp();
        return 84;
    }
    try {
        Parsing parsing(argv[1]);
        parsing.openfile();
        std::vector<RayTracer::Sphere> spheres = parsing.getSpheres();
        std::vector<RayTracer::Plane> planes = parsing.getPlanes();
        std::vector<RayTracer::RectangleFroms> rectangles =
            parsing.getRectangleFroms();
        std::vector<RayTracer::Cone> cones = parsing.getCones();
        std::vector<RayTracer::SierpinskiPyramid> sierpinskiPyramids = parsing.getSierpinskiPyramids();
        std::vector<Torch> points = parsing.getLightPoints();
        std::vector<RayTracer::InfiniteCylinder> infiniteCylinders =
            parsing.getInfiniteCylinders();
        std::vector<RayTracer::Cylinder> cylinders = parsing.getCylinders();
        std::vector<RayTracer::InfiniteCone> infiniteCones =
            parsing.getInfiniteCones();
        std::vector<RayTracer::TriangularPrism> triangularPrisms =
            parsing.getTriangularPrisms();

        std::vector<IForms *> allForms;
        for (auto &sphere : spheres)
            allForms.push_back(&sphere);
        for (auto &plane : planes)
            allForms.push_back(&plane);
        for (auto &rectangle : rectangles)
            allForms.push_back(&rectangle);
        for (auto &cone : cones)
            allForms.push_back(&cone);
        for (auto &cylinder : infiniteCylinders)
            allForms.push_back(&cylinder);
        for (auto &prism : triangularPrisms)
            allForms.push_back(&prism);
        for (auto& pyramid : sierpinskiPyramids) allForms.push_back(&pyramid);

        std::cout << "P3\n"
                << parsing.getWinWidth() << " " << parsing.getWinHeight()
                << "\n255\n";
        for (size_t y = 0; y < parsing.getWinHeight(); y++) {
            for (size_t x = 0; x < parsing.getWinWidth(); x++) {
                double u = double(x) / parsing.getWinWidth();
                double v = double(y) / parsing.getWinHeight();
                RayTracer::Ray ray = parsing.getCam().ray(u, v);
                math::Vector3D color =
                    traceRay(ray, allForms, parsing.getCam().origin, points);

                write_color(color);
            }
        }
    } catch(const std::exception &e) {
        std::cerr << e.what() << std::endl;
        return 84;
    }
    return 0;
}
