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

        Vector direction;
    };
}
