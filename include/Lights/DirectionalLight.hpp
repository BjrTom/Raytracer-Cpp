/*
** EPITECH PROJECT, 2025
** raytracer
** File description:
** Light
*/

#pragma once

#include "LightSource.hpp"
#include "Vector.hpp"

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
        Color getLightColor(const Scene &, const Point &,
            const std::unique_ptr<rt::Hittable> &) const override { return Color(); } //TODO

        Vector direction;
    };
}
