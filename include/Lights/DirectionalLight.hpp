/*
** EPITECH PROJECT, 2025
** raytracer
** File description:
** Light
*/

#pragma once

#include "LightSource.hpp"
#include "Vector.hpp"
#include "Scene.hpp"

namespace rt
{
    class DirectionalLight: virtual public LightSource {
    public:
        DirectionalLight(const Vector &direction):
            LightSource(), direction(direction) {}
        DirectionalLight(const Vector &direction, const float &brightness, const Color &color):
            LightSource(brightness, color), direction(direction) {}
        ~DirectionalLight() override {}

        Vector getVector(const Point &) const override { return this->direction; }
        Color getLightColor(const Scene &scene, const Point &hPoint,
            const std::unique_ptr<rt::Hittable> &obj) const override
        {
            Vector lightVec = this->direction * -1;
            Ray lightRay = Ray(hPoint, lightVec);
            Point p;
            bool isBlocked = false;
            double brightness = 0;
            Color rayColor;

            if (obj->hits(lightRay, p, 1))
                if (not (IS_CLOSE(p, hPoint)))
                    isBlocked = true;
            for (auto &lookedObj: scene.objs) {
                if (lookedObj->origin == obj->origin and lookedObj->color == obj->color)
                    continue;
                if (lookedObj->hits(lightRay, p, 2)) {
                    if (IS_CLOSE(Vector(p - lightRay.origin).normalize(), lightVec.normalize())) {
                        isBlocked = true;
                        break;
                    }
                }
            }
            if (not isBlocked) {
                Vector normal = obj->getNormal(hPoint);
                if ((Vector(obj->origin + normal) - (lightRay.origin + lightRay.direction * 10)).length()
                    > (Vector(obj->origin - normal) - (lightRay.origin + lightRay.direction * 10)).length())
                    normal *= -1;
                double incidence = std::abs(obj->getNormal(hPoint).getIncidence(lightVec) - 90);
                brightness = this->brightness * (incidence / 90);
                rayColor = this->color;
            }
            return rayColor * brightness;
        }

        Vector direction;
    };
}
