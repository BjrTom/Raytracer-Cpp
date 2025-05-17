/*
** EPITECH PROJECT, 2025
** raytracer
** File description:
** Light
*/

#pragma once

#include "Color.cuh"

namespace rt
{
    class AmbiantLight {
    public:
        __device__ AmbiantLight(): brightness(0.1), color({255, 255, 255}) {}
        __device__ AmbiantLight(const double &brightness, const Color &color):
            brightness(brightness), color(color) {}
        __device__ ~AmbiantLight() {}

        double brightness;
        Color color;
    };
}
