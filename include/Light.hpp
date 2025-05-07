/*
** EPITECH PROJECT, 2025
** raytracer
** File description:
** Light
*/

#pragma once

#include "Ray3D.hpp"

namespace rt
{

    class LightSource {
        public:
            LightSource(Point origin, float brightness)
                : origin(origin), brightness(brightness) {}

            Point origin;
            float brightness;
    };

} // namespace rt
