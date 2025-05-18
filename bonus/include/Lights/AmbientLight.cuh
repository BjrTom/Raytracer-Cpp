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
    class AmbientLight: public LightSource {
    public:
        __device__ __host__ AmbientLight(): LightSource(0.3) {}
        __device__ __host__ AmbientLight(const float &brightness, const Color &color):
            LightSource (brightness, color) {}
        __device__ __host__ ~AmbientLight() {}

        __device__ Vector getVector(const Point &) const { return {0, 0, 0}; }

        template<typename T>
        __device__ Color getLightColor(const Scene &, const Point &,
            const T &) const { return {0, 0, 0}; }
    };
}
