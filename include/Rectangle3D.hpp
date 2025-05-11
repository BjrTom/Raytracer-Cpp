/*
** EPITECH PROJECT, 2025
** raytracer
** File description:
** Rectangle3D
*/

#pragma once

#include "IAObject3D.hpp"
#include "Hittable.hpp"

namespace rt
{
    class Rectangle3D final : virtual public Hittable  {
    public:
        Rectangle3D(const Point &origin, const Vector &height, const Vector &width, const Vector &depth,
            const Color &color): Hittable (origin, color), height(height), width(width), depth(depth) {}
        ~Rectangle3D() override {}

        bool hits(const Ray3D &, Point &, int) const override { return false; }
        void transform(const Vector &) override {}
        void rotate(const Vector &) override {}
        Vector getNormal(const Point &) const override { return {}; }

        Vector height;
        Vector width;
        Vector depth;
    };
}
