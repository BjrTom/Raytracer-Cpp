/*
** EPITECH PROJECT, 2025
** raytracer
** File description:
** Light
*/

#pragma once

#include "IAObject3D.cuh"

namespace rt
{
    class LightSource: virtual public AObject3D {
    public:
        LightSource(const Point &origin, const Color &color, float brightness):
            AObject3D(origin, color), brightness(brightness) {}

        __device__ Point hits(const Ray &, int) const override { return Point(); }
        void transform(const Vector &) override {}
        void rotate(const Vector &) override {}

        float brightness;
    };
}
