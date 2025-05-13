/*
** EPITECH PROJECT, 2025
** raytracer
** File description:
** IAObject3D
*/

#pragma once

#include "Point.cuh"
#include "Vector.cuh"
#include "Color.cuh"

namespace rt
{
    class AObject3D {
    protected:
        __device__ __host__ AObject3D(): origin(Point()), color(Color()) {}
        __device__ __host__ AObject3D(const Point &origin, const Color &color = {0, 0, 0}):
            origin(origin), color(color) {}

        Point origin;
        Color color;
    public:
        __device__ __host__ void translate(const Vector &var) { this->origin += var; }
        __device__ Point getOrigin() const { return this->origin; }
        __device__ Color getColor() const { return this->color; }
    };
}
