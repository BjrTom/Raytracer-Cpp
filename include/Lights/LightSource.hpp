/*
** EPITECH PROJECT, 2025
** raytracer
** File description:
** LightSource
*/

#pragma once

#include "Color.hpp"
#include "Hittable.hpp"
#include "Ray.hpp"

#include <memory>

#define ERROR_MARGIN 1.0e-2
#define IS_CLOSE(hit, light) std::abs(hit.x - light.x) < ERROR_MARGIN \
                        && std::abs(hit.y - light.y) < ERROR_MARGIN \
                        && std::abs(hit.z - light.z) < ERROR_MARGIN

namespace rt
{
    class Scene;

    class LightSource {
    public:
        LightSource(const float &brightness = 0.8, const Color &color = {255, 255, 255})
        : color(color), brightness(brightness) {};
        virtual ~LightSource() = default;

        virtual Vector getVector(const Point &hPoint) const = 0;

        virtual Color getLightColor(const Scene &scene, const Point &hPoint,
            const std::unique_ptr<rt::Hittable> &obj) const = 0;

        bool isBlocked(const Scene &scene, const Ray &shadowRay,
        const std::unique_ptr<rt::Hittable> &obj) const;

        Color color;
        double brightness;
    };
}
