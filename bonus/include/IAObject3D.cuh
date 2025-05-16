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
        AObject3D(): origin(), color() {}
        AObject3D(const Point &origin, const Color &color = {}):
            origin(origin), color(color) {}

        Point origin;
        Color color;
    public:
        void translate(const Vector &var) { this->origin += var; }
        __device__ __host__ Point getOrigin() const { return this->origin; }
        __device__ __host__ Color getColor() const { return this->color; }
    };
}
