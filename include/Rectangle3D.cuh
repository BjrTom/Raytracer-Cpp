/*
** EPITECH PROJECT, 2025
** raytracer
** File description:
** Rectangle3D
*/

#pragma once

#include "Hittable.cuh"

namespace rt
{
    class Rectangle3D: public Hittable {
    public:
        Rectangle3D(): Hittable(), height(Vector()), width(Vector()), depth(Vector()) {}
        Rectangle3D(const Point &origin, const Vector &height,
            const Vector &width, const Vector &depth, const Color &color):
            Hittable(origin, color), height(height), width(width), depth(depth) {}
        ~Rectangle3D() override {}

        __device__ bool hits(Ray3D &ray, Point &hPoint, int racine) const { return false; }
        void transform(const Vector &) {}
        void rotate(const Vector &) {}

        __device__ Vector getNormal(const Point &) const { return Vector(); }

        Vector height;
        Vector width;
        Vector depth;
    };
}
