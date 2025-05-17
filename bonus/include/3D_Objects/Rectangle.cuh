/*
** EPITECH PROJECT, 2025
** raytracer
** File description:
** Rectangle
*/

#pragma once

#include "IAObject3D.cuh"
#include "Hittable.cuh"

namespace rt
{
    class Rectangle: public Hittable  {
    public:
        Rectangle(): Hittable(), height(), width(), depth() {}
        Rectangle(const Point &origin, const Vector &height, const Vector &width, const Vector &depth,
            const Color &color): Hittable (origin, color), height(height), width(width), depth(depth) {}
        ~Rectangle() {}

        __device__ bool hits(const Ray &, Point &, int) const { return false; }
        __device__ Vector getNormal(const Point &) const { return Vector(); }

        void transform(const Vector &) {}
        void rotate(const Vector &) {}

        Vector height, width, depth;
    };
}
