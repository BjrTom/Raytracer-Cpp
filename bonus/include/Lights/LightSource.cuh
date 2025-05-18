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

    protected:
        template<typename T>
        __device__ bool isBlocked(const Scene &scene, const T &obj, const Ray &shadowRay) const
        {
            for (size_t i = 0;; i += 1) {
                if (SPHERE(i) < scene.sphereSize) {
                    if (this->block(scene.spheres[SPHERE(i)], obj, shadowRay)) return true;
                } else if (PLANE(i) < scene.planeSize) {
                    if (this->block(scene.planes[PLANE(i)], obj, shadowRay)) return true;
                } else if (TRIANGLE(i) < scene.triangleSize) {
                    if (this->block(scene.triangles[TRIANGLE(i)], obj, shadowRay)) return true;
                } else if (RECTANGLE(i) < scene.rectangleSize) {
                    if (this->block(scene.rectangles[RECTANGLE(i)], obj, shadowRay)) return true;
                } else if (CYLINDER(i) < scene.cylinderSize) {
                    if (this->block(scene.cylinders[CYLINDER(i)], obj, shadowRay)) return true;
                } else if (CONE(i) < scene.coneSize) {
                    if (this->block(scene.cones[CONE(i)], obj, shadowRay)) return true;
                } else return false;
            }
        }

    private:
        template<typename U, typename T>
        __device__ bool block(const U &otherObj, const T &obj, const Ray &shadowRay) const
        {
            Point blockPoint;

            if (otherObj.color == obj.color
                and otherObj.origin == obj.origin)
                return false;

            return (otherObj.hits(shadowRay, blockPoint, 2)
                and this->getVector(blockPoint).length() < shadowRay.direction.length()
                and IS_CLOSE(shadowRay.direction.normalize(), this->getVector(blockPoint).normalize()));
        }
    };
}
