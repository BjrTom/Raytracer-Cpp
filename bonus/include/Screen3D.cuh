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
    class Screen3D: public AObject3D {
    public:
        Screen3D(): AObject3D(), width(Vector()), height(Vector()) {}
        Screen3D(const Point &origin, const Vector &width, const Vector &height):
            AObject3D(origin), width(width), height(height) {}

        __device__ __host__ void transform(const Vector &) {}
        __device__ __host__ void rotate(const Vector &) {}

        __device__ Point pointAt(double u, double v, double resX, double resY) const
        { return this->origin + ((this->width * u) / resX) + ((this->height * v) / resY); }

        Vector width;
        Vector height;
    };
}
