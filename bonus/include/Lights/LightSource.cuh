/*
** EPITECH PROJECT, 2025
** raytracer
** File description:
** LightSource
*/

#pragma once

#include <cmath>

#include "Color.cuh"
#include "Hittable.cuh"

#define ERROR_MARGIN 1.0e-2
#define IS_CLOSE(hit, light) std::abs(hit.x - light.x) < ERROR_MARGIN \
                        && std::abs(hit.y - light.y) < ERROR_MARGIN \
                        && std::abs(hit.z - light.z) < ERROR_MARGIN
#define SPHERE(x) x
#define PLANE(x) SPHERE(x) - scene.sphereSize
#define TRIANGLE(x) PLANE(x) - scene.planeSize
#define RECTANGLE(x) TRIANGLE(x) - scene.triangleSize
#define CYLINDER(x) RECTANGLE(x) - scene.rectangleSize
#define CONE(x) CYLINDER(x) - scene.cylinderSize

namespace rt
{
    struct Scene;

    class LightSource {
    public:
        __device__ __host__ LightSource(const float &brightness = 0.8, const Color &color = {255, 255, 255}):
            color(color), brightness(brightness) {}

        __device__ Vector getVector(const Point &hPoint) const {}

        template<typename T>
        __device__ Color getLightColor(const Scene &scene, const Point &hPoint, const T &obj) const {}

        Color color;
        double brightness;
    };
}
