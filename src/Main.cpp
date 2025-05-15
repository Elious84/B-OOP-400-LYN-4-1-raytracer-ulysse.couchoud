/*
** EPITECH PROJECT, 2025
** Untitled (Workspace)
** File description:
** Main
*/

#include "../include/Include.hpp"
#include "../include/Vector3D.hpp"
#include "../include/Point3D.hpp"
#include "../include/Sphere.hpp"
#include "../include/Ray.hpp"
#include "../include/Camera.hpp"
#include "../include/RectangleFroms.hpp"
#include "../include/Torch.hpp"
#include "../include/Plane.hpp"
#include "../include/InfiniteCone.hpp"
#include "../include/Cone.hpp"
#include "../include/InfiniteCylinder.hpp"
#include "../include/Parsing.hpp"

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

math::Vector3D normalize(const math::Vector3D &v) {
    double length = std::sqrt(v.dot(v));
    return v / length;
}

// Add a new function for recursive ray tracing
math::Vector3D traceRay(RayTracer::Ray ray, std::vector<IForms*> forms,
                     math::Point3D cam_org, std::vector<Torch> lights,
                     int depth = 0, int maxDepth = 3) {

    // Base case: max recursion depth reached
    if (depth >= maxDepth) {
        return math::Vector3D(0, 0, 0);
    }
    IForms* hitForm = nullptr;
    double closestDistance = INFINITY;
    math::Point3D closestIntersection;
    // Find the closest intersection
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
    // If no intersection, return background color
    if (hitForm == nullptr) {
        return math::Vector3D(0, 0, 0);
    }
    // Calculate the primary color using the Phong model
    math::Vector3D normal = hitForm->getIncidence();
    normal = normal * (1.0 / normal.length());
    math::Vector3D viewDir = closestIntersection - cam_org;
    viewDir = viewDir * (1.0 / viewDir.length());
    // Check for shadows
    bool inShadow = false;
    for (auto light : lights) {
        // Direction de l'intersection vers la lumière (pas l'inverse)
        math::Vector3D lightDir = light.getOrigin() - closestIntersection;
        double distanceToLight = lightDir.length();
        // Normaliser la direction
        lightDir = lightDir * (1.0 / distanceToLight);
        // Créer le rayon d'ombre avec un petit décalage pour éviter l'auto-intersection
        RayTracer::Ray shadowRay(closestIntersection + lightDir * 0.001, lightDir);

        for (auto form : forms) {
            // Vérifie si un autre objet intercepte le rayon d'ombre
            if (form != hitForm && form->hits(shadowRay)) {
                // S'assurer que l'objet est bien entre le point et la lumière
                math::Point3D hitPoint = form->getIntersection();
                double hitDistance = (hitPoint - shadowRay.origin).length();
                if (hitDistance < distanceToLight) {
                    inShadow = true;
                    break;
                }
            }
        }
        if (inShadow) break; // Si déjà dans l'ombre, inutile de vérifier les autres lumières
    }
    Color finalColor;
    if (inShadow) {
        // Apply ambient lighting only if in shadow
        finalColor = Color(hitForm->getColor()._color) * 0.2;
    } else {
        // Calculate full Phong illumination
        finalColor = lights[0].calculatePhong(
            closestIntersection,
            normal,
            viewDir,
            hitForm->getMaterial()
        );
    }
    // Calculate reflection if the material is reflective
    float reflectivity = hitForm->getMaterial().getReflectivity();
    if (reflectivity > 0 && depth < maxDepth) {
        // Calculate reflection ray direction: R = 2(N·V)N - V
        math::Vector3D reflectionDir = normal * (2 * normal.dot(ray.direction * -1)) + ray.direction;
        reflectionDir = reflectionDir.normalize();
        // Create reflection ray with a small offset to avoid self-intersection
        RayTracer::Ray reflectionRay(
            closestIntersection + reflectionDir * 0.001,
            reflectionDir
        );
        // Recursively trace the reflection ray
        math::Vector3D reflectionColor = traceRay(
            reflectionRay, forms, cam_org, lights, depth + 1, maxDepth
        );
        // Blend the original color with the reflection
        // Convert to float3D for easier math operations
        float3D originalColor = float3D(
            finalColor._color._r / 255.0f,
            finalColor._color._g / 255.0f,
            finalColor._color._b / 255.0f
        );
        float3D reflColor = float3D(
            reflectionColor.x / 255.0f,
            reflectionColor.y / 255.0f,
            reflectionColor.z / 255.0f
        );
        // Linear interpolation between original color and reflection
        float3D blendedColor = originalColor * (1.0f - reflectivity) +
                              reflColor * reflectivity;
        // Convert back to Color
        finalColor = Color(ColorRGB(
            Color::rogn(blendedColor.r * 255),
            Color::rogn(blendedColor.g * 255),
            Color::rogn(blendedColor.b * 255)
        ));
    }
    return math::Vector3D(
        finalColor._color._r,
        finalColor._color._g,
        finalColor._color._b
    );
}

int main(int argc, char **argv)
{
    if (argc != 2) {
        printHelp();
        return 84;
    }
    Parsing parsing(argv[1]);
    parsing.openfile();

    std::vector<RayTracer::Sphere> spheres = parsing.getSpheres();
    std::vector<RayTracer::Plane> planes = parsing.getPlanes();
    std::vector<RayTracer::RectangleFroms> rectangles = parsing.getRectangleFroms();
    std::vector<RayTracer::Cone> cones = parsing.getCones();
    std::vector<Torch> points = parsing.getLightPoints();
    std::vector<RayTracer::InfiniteCylinder> infiniteCylinders = parsing.getInfiniteCylinders();
    std::vector<RayTracer::Cylinder> cylinders = parsing.getCylinders();
    std::vector<RayTracer::InfiniteCone> infiniteCones = parsing.getInfiniteCones();

    std::vector<IForms *> forms;
    for (std::size_t i = 0; i < spheres.size(); i++) {
        forms.push_back(&spheres[i]);
    }
    for (std::size_t i = 0; i < cylinders.size(); i++) {
        forms.push_back(&cylinders[i]);
    }
    for (std::size_t i = 0; i < infiniteCylinders.size(); i++) {
        forms.push_back(&infiniteCylinders[i]);
    }
    for (std::size_t i = 0; i < infiniteCones.size(); i++) {
        forms.push_back(&infiniteCones[i]);
    }
    for (std::size_t i = 0; i < cones.size(); i++) {
        forms.push_back(&cones[i]);
    }
    for (std::size_t i = 0; i < rectangles.size(); i++) {
        forms.push_back(&rectangles[i]);
    }
    for (std::size_t i = 0; i < planes.size(); i++) {
        forms.push_back(&planes[i]);
    }
    std::cout << "P3\n" << parsing.getWinWidth() << " " << parsing.getWinHeight() << "\n255\n";
    for (std::size_t y = 0; y < parsing.getWinHeight(); y++) {
        for (std::size_t x = 0; x < parsing.getWinWidth(); x++) {
            double u = static_cast<double>(x) / parsing.getWinWidth();
            double v = static_cast<double>(y) / parsing.getWinHeight();
            RayTracer::Ray cam_r = parsing.getCam().ray(u, v);

            math::Vector3D pixelColor = traceRay(cam_r, forms, parsing.getCam().origin, points);
            write_color(pixelColor);
        }
    }
    return 0;
}
