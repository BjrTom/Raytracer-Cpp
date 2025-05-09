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
    class Screen3D: virtual public AObject3D {
    public:
        Screen3D(): AObject3D() {}
        Screen3D(const Point &origin, const Vector &height, const Vector &width):
            AObject3D(origin), height(height), width(width) {}
        ~Screen3D() override {}

        __device__ Point hits(const Ray &, int) const override { return Point(); }
        void transform(const Vector &) override {}
        void rotate(const Vector &) override {}

        __device__ Point pointAt(double u, double v)
        { return this->origin + (this->width * u + this->height * v); }

        Vector height;
        Vector width;
    };
}
