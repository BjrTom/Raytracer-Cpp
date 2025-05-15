/*
** EPITECH PROJECT, 2025
** raytracer
** File description:
** LightSource
*/

#pragma once

#include "Color.hpp"

namespace rt
{
    class LightSource {
    public:
        LightSource(const float &brightness = 0.8, const Color &color = {255, 255, 255})
        : color(color), brightness(brightness) {};
        virtual ~LightSource() = default;

        Color color;
        double brightness;
    };
}
