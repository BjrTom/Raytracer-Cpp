/*
** EPITECH PROJECT, 2025
** raytracer
** File description:
** Light
*/

#pragma once

#include "LightSource.cuh"

namespace rt
{
    class PointLight: public LightSource {
    public:
        PointLight(): LightSource(), origin() {}
        PointLight(const Point &origin): LightSource(), origin(origin) {}
        PointLight(const Point &origin, float brightness, const Color &color):
            LightSource(brightness, color), origin(origin) {}
        ~PointLight() {}

        __device__ Vector getVector(const Point &hPoint) const
        { return hPoint - this->origin; }

        template<typename T>
        __device__ Color getLightColor(const Scene &scene, const Point &hPoint, const T &obj) const
        {
            Vector shadowVec(this->getVector(hPoint));
            Ray shadowRay(this->origin, shadowVec);
            Point lightHPoint;
            Color rayColor;
            double incidence = 0;
            double brightness = 0;

            if (not obj.hits(shadowRay, lightHPoint, 2))
                return rayColor;
            if (not this->isBlocked(scene, shadowRay, obj)
                and IS_CLOSE(hPoint, lightHPoint)) {
                Vector normal(obj.getNormal(hPoint));
                if ((Vector(obj.origin + normal) - shadowRay.origin).length()
                    > (Vector(obj.origin - normal) - shadowRay.origin).length())
                    normal *= -1;
                incidence = std::abs(normal.getIncidence(shadowVec) - 90);
                brightness = this->brightness * (incidence / 90);
                rayColor = this->color;
            }
            return rayColor * brightness;
        }

        Point origin;
    private:
        template<typename T>
        __device__ bool isBlocked(const Scene &scene, const Ray &shadowRay, const T &obj) const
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

        template<typename U, typename T>
        __device__ bool block(const U &otherObj, const T &obj, const Ray &shadowRay) const
        {
            Point blockPoint;

            if (otherObj.color == obj.color and otherObj.origin == obj.origin)
                return false;
            if (otherObj.hits(shadowRay, blockPoint, 2)
                and this->getVector(blockPoint).length() < shadowRay.direction.length()
                and IS_CLOSE(shadowRay.direction.normalize(), this->getVector(blockPoint).normalize())) {
                return true;
            }
            return false;
        }
    };
}
