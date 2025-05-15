/*
** EPITECH PROJECT, 2025
** raytracer
** File description:
** Light
*/

#pragma once

#include "LightSource.hpp"
#include "Point.hpp"

namespace rt
{
    class PointLight: virtual public LightSource {
    public:
        PointLight(const Point &origin):
            LightSource(), origin(origin) {}
        PointLight(const Point &origin, float brightness, const Color &color):
            LightSource(brightness, color), origin(origin) {}
        ~PointLight() override {};

        Vector getVector(const Point &hPoint) const override
        { return hPoint - this->origin; }

        Color getLightColor(const Scene &scene, const Point &hPoint,
            const std::unique_ptr<rt::Hittable> &obj) const override
        {
            Vector shadowVec = this->getVector(hPoint);
            Ray shadowRay(this->origin, shadowVec);
            Point lightHPoint;
            double incidence = 0;
            Color rayColor;
            double brightness = 0;

            if (not obj->hits(shadowRay, lightHPoint, 2))
                return rayColor;
            if (not this->isBlocked(scene, shadowRay, obj)
                && IS_CLOSE(hPoint, lightHPoint)) {
                Vector normal = obj->getNormal(hPoint);
                if ((Vector(obj->origin + normal) - shadowRay.origin).length()
                    > (Vector(obj->origin - normal) - shadowRay.origin).length())
                    normal *= -1;
                incidence = std::abs(obj->getNormal(hPoint).getIncidence(shadowVec) - 90);
                brightness = this->brightness * (incidence / 90);
                rayColor = this->color;
            }
            return rayColor * brightness;
        }
        Point origin;
    };
}

