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

        Point origin;
    };
}
