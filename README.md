# Raytracer Documentation

## Table of Contents
1. [Introduction](#introduction)
2. [Project Architecture](#project-architecture)
3. [Core Components](#core-components)
   - [Vector and Point Mathematics](#vector-and-point-mathematics)
   - [Ray Definition](#ray-definition)
   - [Camera System](#camera-system)
4. [Geometric Shapes](#geometric-shapes)
   - [Sphere](#sphere)
   - [Plane](#plane)
   - [Cylinder](#cylinder)
   - [Cone](#cone)
   - [Rectangle](#rectangle)
   - [Triangular Prism](#triangular-prism)
   - [Sierpinski Pyramid](#sierpinski-pyramid)
5. [Materials and Colors](#materials-and-colors)
   - [Color Models](#color-models)
   - [Material Properties](#material-properties)
   - [Textures](#textures)
6. [Lighting System](#lighting-system)
   - [Phong Reflection Model](#phong-reflection-model)
   - [Shadows](#shadows)
7. [Advanced Rendering Techniques](#advanced-rendering-techniques)
   - [Reflection](#reflection)
   - [Refraction](#refraction)
   - [Fresnel Effect](#fresnel-effect)
8. [Scene Configuration](#scene-configuration)
   - [Parsing System](#parsing-system)
   - [Configuration Format](#configuration-format)
9. [Command Interface](#command-interface)
10. [Optimization Techniques](#optimization-techniques)

## Introduction

This Raytracer is a computer graphics rendering system developed in C++ that creates photorealistic images by simulating the physical behavior of light. It uses a technique called ray tracing, which traces the path of light rays through a scene and calculates their interactions with virtual objects to generate realistic images.

Unlike rasterization (which projects 3D objects onto a 2D plane), ray tracing simulates the actual physics of light to create more accurate shadows, reflections, and other optical effects. This makes it particularly suitable for generating high-quality images with realistic lighting.

## Project Architecture

The project follows an object-oriented approach with a clear hierarchy of classes:

```
┌────────────────┐     ┌───────────────┐     ┌───────────────┐
│ Interface      │     │ Abstract      │     │ Concrete      │
│ Classes        │     │ Classes       │     │ Classes       │
├────────────────┤     ├───────────────┤     ├───────────────┤
│ IForms         │────▶│ AForms        │────▶│ Sphere        │
│ ILight         │────▶│ ALight        │────▶│ Plane         │
│ IMaterials     │────▶│ AMaterials    │     │ Cylinder      │
└────────────────┘     └───────────────┘     │ Cone          │
                                            │ Rectangle     │
                                            │ TriangularPrism│
                       ┌───────────────┐     │ SierpinskiPyramid│
                       │ Utility       │     │ Torch         │
                       │ Classes       │     └───────────────┘
                       ├───────────────┤
                       │ Point3D       │
                       │ Vector3D      │
                       │ Ray           │
                       │ Color         │
                       │ Texture       │
                       │ Rectangle3D   │
                       │ Parsing       │
                       └───────────────┘
```

This architecture supports a high level of modularity, allowing easy addition of new shapes or rendering features.

## Core Components

### Vector and Point Mathematics

The `Vector3D` and `Point3D` classes are the mathematical foundation of the raytracer. They provide essential operations for calculations in 3D space.

#### Vector3D

The `Vector3D` class represents a direction in 3D space and implements operations such as:

- Vector addition and subtraction
- Scalar multiplication and division
- Dot product
- Normalization

```cpp
// Example of vector operations
math::Vector3D v1(1, 0, 0);
math::Vector3D v2(0, 1, 0);
double dotProduct = v1.dot(v2);  // Returns 0 as vectors are perpendicular
math::Vector3D normalized = v1.normalize();  // Returns (1, 0, 0) as already normalized
math::Vector3D scaled = v1 * 2.0;  // Returns (2, 0, 0)
```

#### Point3D

The `Point3D` class represents a position in 3D space. Key operations include:

- Vector addition (displacement)
- Vector subtraction (to create a vector between two points)

```cpp
// Example of point operations
math::Point3D p1(1, 0, 0);
math::Point3D p2(0, 1, 0);
math::Vector3D v = p2 - p1;  // Creates vector (−1, 1, 0)
math::Point3D p3 = p1 + v;   // Creates point (0, 1, 0), same as p2
```

### Ray Definition

The `Ray` class represents a light ray with:
- An origin point
- A direction vector

```cpp
// Example of ray creation
math::Point3D origin(0, 0, 0);
math::Vector3D direction(1, 0, 0);
RayTracer::Ray ray(origin, direction);
```

### Camera System

The camera system defines the viewpoint and view rectangle for rendering:

```
      ┌─────────────┐
      │             │
      │   Screen    │
      │             │
      └─────────────┘
             ▲
             │
             │ ray
             │
             │
         Camera
      (view point)
```

The `Camera` class uses a position (origin) and a screen rectangle (`Rectangle3D`) to generate rays for each pixel in the output image:

```cpp
RayTracer::Ray Camera::ray(double u, double v)
{
    math::Point3D point = this->screen.pointAt(u, v);
    math::Vector3D direction = point - this->origin;
    return RayTracer::Ray(this->origin, direction);
}
```

## Geometric Shapes

All shapes in the raytracer implement the `IForms` interface, which requires:
- Ray intersection testing (`hits` and `hitsVerif` methods)
- Normal vector calculation (`getIncidence` method)
- Material and color handling

### Sphere

A sphere is defined by a center point and a radius. The intersection of a ray with a sphere is calculated by solving a quadratic equation.

#### Mathematical Basis

For a ray with origin $O$ and direction $D$, and a sphere with center $C$ and radius $r$, we solve:

$$(O + tD - C)^2 = r^2$$

This expands to a quadratic equation:

$$a = D \cdot D$$
$$b = 2D \cdot (O - C)$$
$$c = (O - C) \cdot (O - C) - r^2$$

The discriminant $\Delta = b^2 - 4ac$ determines the number of intersections:
- $\Delta < 0$: No intersection
- $\Delta = 0$: One intersection (ray is tangent)
- $\Delta > 0$: Two intersections (ray passes through)

```cpp
bool RayTracer::Sphere::hits(RayTracer::Ray ray)
{
    math::Vector3D oc = ray.origin - _center;

    double a = ray.direction.dot(ray.direction);
    double b = 2.0 * oc.dot(ray.direction);
    double c = oc.dot(oc) - (_radius * _radius);
    double discriminant = b * b - 4 * a * c;

    if (discriminant < 0)
        return false;
    else {
        double t1 = (-b - sqrt(discriminant)) / (2 * a);
        double t2 = (-b + sqrt(discriminant)) / (2 * a);
        double t = (t1 > 0) ? t1 : t2;

        intersection = ray.origin + ray.direction * t;
        // Texture mapping calculation and color assignment
        return true;
    }
}
```

### Plane

A plane is defined by a point and a normal vector. The intersection is calculated using the plane equation.

#### Mathematical Basis

For a ray with origin $O$ and direction $D$, and a plane with normal $N$ and a point on the plane $P$, we solve:

$$(O + tD - P) \cdot N = 0$$

Solving for $t$:

$$t = \frac{(P - O) \cdot N}{D \cdot N}$$

```cpp
bool RayTracer::Plane::hits(RayTracer::Ray ray)
{
    double denom = this->_normal.dot(ray.direction);
    if (denom == 0)
        return false;  // Ray parallel to plane

    math::Vector3D rayToPoint = _point - ray.origin;
    double discriminant = _normal.dot(rayToPoint) / denom;

    if (discriminant <= 0) {
        return false;  // Intersection behind ray origin
    } else {
        intersection = ray.origin + ray.direction * discriminant;
        intersection.col = getColor();
        return true;
    }
}
```

### Cylinder

A cylinder is defined by a center point, an axis vector, a radius, and a height. The intersection calculation handles both the curved surface and the caps.

#### Mathematical Basis

For the curved surface, we need to solve a quadratic equation similar to a sphere, but considering only the components perpendicular to the cylinder axis.

The ray-cylinder intersection equation is:

$$a = (D - (D \cdot A)A) \cdot (D - (D \cdot A)A)$$
$$b = 2(D - (D \cdot A)A) \cdot ((O - C) - ((O - C) \cdot A)A)$$
$$c = ((O - C) - ((O - C) \cdot A)A) \cdot ((O - C) - ((O - C) \cdot A)A) - r^2$$

Where:
- $O$ is the ray origin
- $D$ is the ray direction
- $C$ is the cylinder center
- $A$ is the cylinder axis (normalized)
- $r$ is the cylinder radius

For the caps, we intersect with the planes at the top and bottom of the cylinder and check if the intersection point is within the cap radius.

### Cone

A cone is defined by an apex, an axis vector, an angle, and a height. The intersection calculation handles both the conical surface and the base.

#### Mathematical Basis

The ray-cone intersection is calculated by solving a quadratic equation. For a cone with apex at point $A$, axis direction $V$ (normalized), and half-angle $\alpha$, the intersection equation is:

$$a = D \cdot D \cdot \cos^2(\alpha) - (D \cdot V)^2$$
$$b = 2 \cdot (\cos^2(\alpha) \cdot (O - A) \cdot D - (D \cdot V) \cdot ((O - A) \cdot V))$$
$$c = \cos^2(\alpha) \cdot ((O - A) \cdot (O - A)) - ((O - A) \cdot V)^2$$

Where:
- $O$ is the ray origin
- $D$ is the ray direction

After finding intersection points, we check if they are within the height constraints.

### Rectangle

The `RectangleFroms` class represents a rectangular box defined by a center, size, and rotation. The intersection involves transforming the ray to the rectangle's local space and checking intersection with an axis-aligned bounding box (AABB).

#### Mathematical Basis

First, the ray is transformed from world space to the rectangle's local space using inverse rotation matrices. Then, the intersection with the AABB is calculated by finding the parametric values where the ray enters and exits each slab defined by the box faces.

```cpp
bool RayTracer::RectangleFroms::hits(RayTracer::Ray ray)
{
    // Transform ray to local space
    math::Vector3D originToCenter(
        ray.origin.x - _center.x,
        ray.origin.y - _center.y,
        ray.origin.z - _center.z
    );
    math::Vector3D localOriginVec = applyInverseRotation(originToCenter);
    math::Vector3D localDirection = applyInverseRotation(ray.direction);
    math::Point3D localOrigin(
        _center.x + localOriginVec.x,
        _center.y + localOriginVec.y,
        _center.z + localOriginVec.z
    );
    RayTracer::Ray localRay(localOrigin, localDirection);
    
    // Intersect with AABB in local space
    double t_min;
    math::Vector3D normal;
    if (intersectAABB(localRay, t_min, normal)) {
        // Transform intersection point back to world space
        // ...
        return true;
    }
    return false;
}
```

### Triangular Prism

The triangular prism is represented by its triangular faces. Ray-triangle intersection is calculated using the Möller-Trumbore algorithm.

#### Mathematical Basis

The Möller-Trumbore algorithm directly calculates the barycentric coordinates of the intersection point on the triangle:

For a triangle with vertices $V0$, $V1$, and $V2$, and a ray with origin $O$ and direction $D$, we solve:

$$O + tD = (1 - u - v)V0 + uV1 + vV2$$

Where $t$ is the distance along the ray, and $u$ and $v$ are barycentric coordinates. If $0 \leq u \leq 1$, $0 \leq v \leq 1$, and $u + v \leq 1$, then the point is inside the triangle.

### Sierpinski Pyramid

The Sierpinski pyramid is a fractal shape created by recursively subdividing a tetrahedron. The implementation generates triangles that form the fractal and tests ray intersections with each triangle.

```cpp
void RayTracer::SierpinskiPyramid::sierpinskiTetrahedron(
    const math::Point3D& a, const math::Point3D& b, 
    const math::Point3D& c, const math::Point3D& d, int depth)
{
    if (depth == 0) {
        // Add triangles for the tetrahedron
        addTriangle(a, b, c); // Base
        addTriangle(a, b, d); // Face 1
        addTriangle(b, c, d); // Face 2
        addTriangle(a, c, d); // Face 3
        return;
    }
    
    // Calculate midpoints
    math::Point3D ab = midpoint(a, b);
    math::Point3D bc = midpoint(b, c);
    math::Point3D ca = midpoint(c, a);
    math::Point3D ad = midpoint(a, d);
    math::Point3D bd = midpoint(b, d);
    math::Point3D cd = midpoint(c, d);
    
    // Recursively create smaller tetrahedra
    sierpinskiTetrahedron(a, ab, ca, ad, depth - 1);
    sierpinskiTetrahedron(ab, b, bc, bd, depth - 1);
    sierpinskiTetrahedron(ca, bc, c, cd, depth - 1);
    sierpinskiTetrahedron(ad, bd, cd, d, depth - 1);
}
```

## Materials and Colors

### Color Models

The raytracer supports both RGB and HSL color models:

- `ColorRGB`: Represents colors using red, green, and blue components (0-255)
- `ColorHSL`: Represents colors using hue, saturation, and lightness (0.0-1.0)

Conversion methods allow switching between these models:

```cpp
ColorRGB Color::HSL_to_RGB(ColorHSL hsl)
{
    // Convert HSL to RGB
    // ...
}

ColorHSL Color::RGB_to_HSL(ColorRGB rgb)
{
    // Convert RGB to HSL
    // ...
}
```

### Material Properties

The `AMaterials` class defines the optical properties of surfaces:

- **Ambient**: How much ambient light the material reflects
- **Diffuse**: How much diffuse light the material reflects
- **Specular**: How much specular light the material reflects
- **Shininess**: Controls the size and sharpness of specular highlights
- **Reflectivity**: How reflective the material is (0.0-1.0)
- **Transparency**: How transparent the material is (0.0-1.0)
- **Refractive Index**: Affects how light bends when passing through (1.0 for air, ~1.5 for glass)

The class provides predefined materials like `Default()` and `Glass()`:

```cpp
static AMaterials Glass() {
    return AMaterials(
        {0.1f, 0.1f, 0.1f},      // ambient
        {0.1f, 0.1f, 0.1f},      // diffuse
        {0.9f, 0.9f, 0.9f},      // specular
        128.0f,                  // shininess
        0.1f,                    // reflectivity
        0.9f,                    // transparency
        1.5f                     // refractive index for glass
    );
}
```

### Textures

The `Texture` class handles loading and mapping textures to surfaces. Textures are loaded from PPM (P3) files and stored as a grid of RGB values.

For spheres, texture coordinates are calculated using the spherical angles:

```cpp
// Calculate UV coordinates for the intersection
math::Vector3D normal = (intersection - _center).normalize();
double u = 0.5 + (atan2(normal.z, normal.x) / (2 * M_PI));
double v = 0.5 - (asin(normal.y) / M_PI);

// Apply texture if available
if (texture != nullptr) {
    u = std::clamp(u, 0.0, 1.0);
    v = std::clamp(v, 0.0, 1.0);
    int x = static_cast<int>(u * texture->getWidth());
    int y = static_cast<int>(v * texture->getHeight());
    
    if (x >= 0 && x < texture->getWidth() && y >= 0 && y < texture->getHeight()) {
        int index = y * texture->getWidth() + x;
        const math::Vector3D &pixelColor = this->_pixels[index];
        // Apply texture color
    }
}
```

## Lighting System

### Phong Reflection Model

The lighting system implements the Phong reflection model, which calculates the color of a surface point as the sum of ambient, diffuse, and specular components:

$$I = I_{ambient} + I_{diffuse} + I_{specular}$$

- **Ambient**: A constant light value applied to all surfaces
- **Diffuse**: Light scattered equally in all directions, based on the angle between the surface normal and light direction
- **Specular**: Reflections of the light source, creating highlights on shiny surfaces

```cpp
Color ALight::calculatePhong(const math::Point3D& intersection,
                           const math::Vector3D& normal,
                           const math::Vector3D& viewDir,
                           const AMaterials& material,
                           const Color &surfaceAlbedo)
{
    math::Vector3D lightDir = (position - intersection);
    double distance = lightDir.length();
    lightDir = lightDir * (1.0 / distance);

    // Diffuse component
    double diff = std::max(normal.dot(lightDir), 0.0);
    Color diffuse = surfaceAlbedo * material.getDiffuse() * (diff * intensity);

    // Specular component
    math::Vector3D reflection = lightDir - normal * (2.0 * normal.dot(lightDir));
    double spec = std::pow(std::max(viewDir.dot(reflection), 0.0), material.getShininess());
    Color specular = color * material.getSpecular() * (spec * intensity);

    // Ambient component
    Color ambient = color * material.getAmbient() * (intensity * getAmbient());

    // Attenuation with distance
    double attenuation = 1.0 / (1.0 + 0.09 * distance + 0.032 * distance * distance);

    // Combined lighting
    return (diffuse + specular * getDiffuse()) * attenuation + ambient;
}
```

### Shadows

Shadows are calculated by casting shadow rays from the intersection point to each light source. If the ray hits any object before reaching the light, the point is in shadow:

```cpp
bool inShadow = false;
for (auto light : lights) {
    math::Vector3D lightDir = light.getOrigin() - closestIntersection;
    double distanceToLight = lightDir.length();
    lightDir = lightDir * (1.0 / distanceToLight);
    RayTracer::Ray shadowRay(closestIntersection + lightDir * 0.001, lightDir);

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
```

## Advanced Rendering Techniques

### Reflection

Reflection is implemented by recursively tracing rays from the intersection point in the reflection direction:

```cpp
float reflectivity = hitForm->getMaterial().getReflectivity();
if (reflectivity > 0 && depth < maxDepth) {
    math::Vector3D reflectionDir =
        normal * (2 * normal.dot(ray.direction * -1)) + ray.direction;
    reflectionDir = reflectionDir.normalize();
    RayTracer::Ray reflectionRay(
        closestIntersection + reflectionDir * 0.001, reflectionDir);
    math::Vector3D reflectionColor = traceRay(reflectionRay, forms,
        cam_org, lights, depth + 1, maxDepth);
    
    // Blend original color with reflection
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
```

### Refraction

Refraction is implemented using Snell's Law to calculate the direction of the refracted ray:

```cpp
math::Vector3D refract(const math::Vector3D &incident,
    const math::Vector3D &normal, float eta)
{
    float cosI = -incident.dot(normal);
    float sinT2 = eta * eta * (1.0f - cosI * cosI);
    if (sinT2 > 1.0f) {
        return math::Vector3D(0, 0, 0);// Total internal reflection
    }
    float cosT = sqrt(1.0f - sinT2);
    return incident * eta + normal * (eta * cosI - cosT);
}
```

This is then used to trace refracted rays:

```cpp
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
        // Trace refracted ray
        // ...
    }
}
```

### Fresnel Effect

The Fresnel effect simulates how the reflectivity of a surface changes with the viewing angle:

```cpp
float fresnel(float cosI, float etaI, float etaT)
{
    float r0 =
        ((etaI - etaT) / (etaI + etaT)) * ((etaI - etaT) / (etaI + etaT));
    return r0 + (1.0f - r0) * std::pow(1.0f - cosI, 5);
}
```

## Scene Configuration

### Parsing System

The `Parsing` class loads scene configurations from libconfig files and initializes the raytracer's objects:

```cpp
int Parsing::openfile()
{
    libconfig::Config cfg;

    try {
        cfg.readFile(_filename.c_str());
    } catch (const libconfig::ParseException &pex) {
        // Handle parsing error
        return EXIT_FAILURE;
    }

    this->parseCamera(cfg.lookup("camera"));
    this->parseMaterials(cfg.lookup("materials"));
    this->parsePrimitives(cfg.lookup("primitives"));
    this->parseLights(cfg.lookup("lights"));
    return 0;
}
```

### Configuration Format

Scene configurations are defined in a structured format that includes camera settings, primitives, lights, and materials:

```
// Configuration of the camera
camera:
{
    resolution = { width = 1000; height = 1000; };
    position = { x = 0.0; y = 0.0; z = -10.0; };
    rotation = { x = 0.0; y = 0.0; z = 0.0; };
    fieldOfView = 72.0;
};

// Primitive in the scene
primitives:
{
    spheres = (
        { x = 0.0; y = 0.6; z = 1.0; r = 0.3; color = { r = 255; g = 64; b = 64; }; material = "ceramic";}
    );
    // Other primitives...
};

// Light configuration
lights:
{
    ambient = 0.4;
    diffuse = 0.6;
    point = (
        {
            position = { x = 0.0; y = 0.0; z = -2.0; };
            color = { r = 255; g = 255; b = 255; };
            intensity = 1.0;
        }
    );
};

// Material configuration
materials:
{
    all = (
        {
            name = "ceramic";
            ambient = { r = 0.2; g = 0.2; b = 0.3; };
            diffuse = { r = 0.7; g = 0.7; b = 0.9; };
            specular = { r = 0.8; g = 0.8; b = 1.0; };
            shininess = 50.0;
            transparency = 0.0;
            refraction = 1.7;
            reflection = 0.5;
        },
        // Other materials...
    );
};
```

## Command Interface

The raytracer includes a simple command interface (`Command` class) that processes commands from standard input:

```cpp
void Command::main_loop()
{
    while (std::getline(std::cin, _buff)){
        handle_command();
    }
}
```

The command panel supports basic operations like adding or removing objects, and generating images.

## Optimization Techniques

The raytracer implements several optimization techniques:

1. **Early Ray Termination**: The `hitsVerif` method quickly checks if a ray hits an object without calculating detailed intersection information.

2. **Local Transformations**: Shapes like rectangles and triangular prisms transform rays to their local space for simpler intersection calculations.

3. **Recursive Depth Limit**: The maximum recursion depth for reflection and refraction is limited to prevent excessive computation:

```cpp
if (depth >= maxDepth) {
    return math::Vector3D(0, 0, 0);
}
```

4. **Shadow Ray Epsilon**: A small offset is applied to shadow rays to prevent self-intersection:

```cpp
RayTracer::Ray shadowRay(closestIntersection + lightDir * 0.001, lightDir);
```

---

This raytracer is a sophisticated rendering system with support for multiple geometric shapes, advanced lighting models, and realistic material properties. The modular design allows for easy extension with new shapes and rendering features.