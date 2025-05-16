/*
** EPITECH PROJECT, 2025
** raytracer
** File description:
** Rectangle
*/

#pragma once

#include "IAObject3D.hpp"
#include "Hittable.hpp"

namespace rt
{
    class Rectangle: virtual public Hittable  {
    public:
        Rectangle(const Point &origin, const Vector &height, const Vector &width, const Vector &depth,
            const Color &color): Hittable (origin, color), height(height), width(width), depth(depth) {}
        ~Rectangle() override {}

        bool hits(const Ray &, Point &, int) const override { return false; }
        void transform(const Vector &) override {}
        void rotate(const Vector &, double) override {}
        Vector getNormal(const Point &) const { return Vector(); }

        Vector height;
        Vector width;
        Vector depth;
    };
}
