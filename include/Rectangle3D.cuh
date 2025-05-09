/*
** EPITECH PROJECT, 2025
** raytracer
** File description:
** Rectangle3D
*/

#pragma once

#include "IAObject3D.cuh"

namespace rt
{
    class Rectangle3D: virtual public AObject3D {
    public:
        Rectangle3D(): AObject3D() {}
        Rectangle3D(const Point &origin, const Vector &height, const Vector &width, const Vector &depth,
            const Color &color): AObject3D(origin, color), height(height), width(width), depth(depth) {}
        ~Rectangle3D() override {}

        __device__ Point hits(const Ray &, int) const override { return Point(); }
        void transform(const Vector &) override {}
        void rotate(const Vector &) override {}

        Vector height;
        Vector width;
        Vector depth;
    };
}
