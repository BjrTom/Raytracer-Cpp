/*
** EPITECH PROJECT, 2025
** raytracer
** File description:
** Light
*/

#pragma once

#include "LightSource.cuh"
#include "stdio.h"
namespace rt
{
    class DirectionalLight: public LightSource {
    public:
        DirectionalLight(): LightSource(), direction() {}
        DirectionalLight(const Vector &direction):
            LightSource(), direction(direction) {}
        DirectionalLight(const Vector &direction, const float &brightness, const Color &color):
            LightSource(brightness, color), direction(direction) {}
        ~DirectionalLight() {}

        __device__ Vector getVector(const Point &) const { return this->direction; }

        template<typename T>
        __device__ Color getLightColor(const Scene &scene, const Point &hPoint, const T &obj) const
        {
            Vector lightVec(this->direction * -1);
            Ray lightRay(hPoint, lightVec);
            Point p;
            Color rayColor;
            double brightness = 0;
            bool isBlocked = false;

            if (obj.hits(lightRay, p, 1))
                if (not (IS_CLOSE(p, hPoint)))
                    isBlocked = true;

            for (size_t i = 0;; i += 1) {
                if (SPHERE(i) < scene.sphereSize) {
                    if (this->lightBlocked(obj, scene.spheres[SPHERE(i)], lightVec, lightRay, p, isBlocked)) break;
                } else if (PLANE(i) < scene.planeSize) {
                    if (this->lightBlocked(obj, scene.planes[PLANE(i)], lightVec, lightRay, p, isBlocked)) break;
                } else if (TRIANGLE(i) < scene.triangleSize) {
                    if (this->lightBlocked(obj, scene.triangles[TRIANGLE(i)], lightVec, lightRay, p, isBlocked)) break;
                } else if (RECTANGLE(i) < scene.rectangleSize) {
                    if (this->lightBlocked(obj, scene.rectangles[RECTANGLE(i)], lightVec, lightRay, p, isBlocked)) break;
                } else if (CYLINDER(i) < scene.cylinderSize) {
                    if (this->lightBlocked(obj, scene.cylinders[CYLINDER(i)], lightVec, lightRay, p, isBlocked)) break;
                } else if (CONE(i) < scene.coneSize) {
                    if (this->lightBlocked(obj, scene.cones[CONE(i)], lightVec, lightRay, p, isBlocked)) break;
                } else break;
            }

            if (not isBlocked) {
                Vector normal = obj.getNormal(hPoint);
                if ((Vector(obj.origin + normal) - (lightRay.origin + lightRay.direction * 10)).length()
                    > (Vector(obj.origin - normal) - (lightRay.origin + lightRay.direction * 10)).length())
                    normal *= -1;
                double incidence = std::abs(normal.getIncidence(lightVec) - 90);
                brightness = this->brightness * (incidence / 90);
                rayColor = this->color;
            }
            return rayColor * brightness;
        }

        Vector direction;
    private:
        template<typename T, typename U>
        __device__ bool lightBlocked(const T &obj, const U &lookedObj, const Vector &lightVec, const Ray &lightRay, Point &p, bool &isBlocked) const
        {
            if (lookedObj.origin == obj.origin and lookedObj.color == obj.color)
                return false;
            if (lookedObj.hits(lightRay, p, 2)
                and IS_CLOSE(Vector(p - lightRay.origin).normalize(), lightVec.normalize())) {
                isBlocked = true;
                return true;
            }
            return false;
        }
    };
}
