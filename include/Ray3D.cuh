/*
** EPITECH PROJECT, 2025
** raytracer
** File description:
** Ray
*/

#pragma once

#include "IAObject3D.cuh"

namespace rt
{
    class Ray3D {
    public:
        __device__ Ray3D(const Point &origin, const Vector &direction):
            origin(origin), direction(direction) {}

        Point origin;
        Vector direction;
    };
}
