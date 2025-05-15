/*
** EPITECH PROJECT, 2025
** raytracer
** File description:
** Light
*/

#pragma once

#include "LightSource.hpp"

namespace rt
{
    class AmbiantLight: virtual public LightSource {
    public:
        AmbiantLight(): LightSource() {}
        AmbiantLight(const float &brightness, const Color &color):
            LightSource(brightness, color) {}
    };
}
