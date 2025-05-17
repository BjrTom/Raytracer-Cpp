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
            Color rayColor;
            Point lightHPoint;
            double incidence = 0;
            double brightness = 0;

            if (not obj.hits(shadowRay, lightHPoint, 2))
                return rayColor;
            if (not this->isBlocked(scene, obj, shadowRay)
                && IS_CLOSE(hPoint, lightHPoint)) {
                Vector normal(obj.getNormal(hPoint));
                if ((Vector(obj.origin + normal) - shadowRay.origin).length()
                    > (Vector(obj.origin - normal) - shadowRay.origin).length())
                    normal *= -1;
                incidence = std::abs(Vector(normal).getIncidence(shadowVec) - 90);
                brightness = this->brightness * (incidence / 90);
                rayColor = this->color;
            }
            return rayColor * brightness;
        }

        Point origin;
    };
}
