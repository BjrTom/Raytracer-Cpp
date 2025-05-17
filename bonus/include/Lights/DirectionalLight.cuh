/*
** EPITECH PROJECT, 2025
** raytracer
** File description:
** Light
*/

#pragma once

#include "LightSource.cuh"

namespace rt
{
    class DirectionalLight: public LightSource {
    public:
        DirectionalLight(): LightSource(), direction() {}
        DirectionalLight(const Vector &direction): LightSource(), direction(direction) {}
        DirectionalLight(const Vector &direction, const float &brightness, const Color &color):
            LightSource(brightness, color), direction(direction) {}
        ~DirectionalLight() {}

        __device__ Vector getVector(const Point &) const { return this->direction; }
        template<typename T>
        __device__ Color getLightColor(const Scene &, const Point &, const T &) const { return Color(); } //TODO

        Vector direction;
    };
}
