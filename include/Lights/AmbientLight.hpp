/*
** EPITECH PROJECT, 2025
** raytracer
** File description:
** Light
*/

#pragma once

#include "Color.hpp"

namespace rt
{
    class AmbientLight : public LightSource {
    public:
        AmbientLight(): LightSource(0.3) {}
        AmbientLight(const float &brightness, const Color &color):
            LightSource (brightness, color) {}
        ~AmbientLight() override {}

        Vector getVector(const Point &) const override { return {0, 0, 0}; }

        Color getLightColor(const Scene &, const Point &,
            const std::unique_ptr<rt::Hittable> &) const override { return {0, 0, 0}; }
    };
}
