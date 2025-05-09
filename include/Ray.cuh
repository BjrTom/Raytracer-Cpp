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
    class Ray {
    public:
        __device__ Ray(): origin(Vector()), direction(Vector()) {}
        __device__ Ray(const Point &origin, const Vector &direction):
            origin(origin), direction(direction) {}

        Vector origin;
        Vector direction;
    };
}
