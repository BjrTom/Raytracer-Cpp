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
    class AmbiantLight {
    public:
        AmbiantLight(): brightness(0.1), color({255, 255, 255}) {}
        AmbiantLight(const float &brightness, const Color &color):
            brightness(brightness), color(color) {}

        double brightness;
        Color color;
    };
}
