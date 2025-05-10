/*
** EPITECH PROJECT, 2025
** raytracer
** File description:
** Rectangle3D
*/

#pragma once

#include "IAObject3D.hpp"

#define WIDTH 192
#define HEIGHT 108

namespace rt
{
    class Screen3D: virtual public AObject3D {
    public:
        Screen3D(): AObject3D() {}
        Screen3D(const Point &origin, const Vector &width, const Vector &height):
            AObject3D(origin), width(width), height(height) {}
        ~Screen3D() override {}

        bool hits(const Ray3D &, Point &, int) const override { return false; }
        void transform(const Vector &) override {}
        void rotate(const Vector &) override {}

        Point pointAt(double u, double v, double resX, double resY) const
        { return this->origin + ((this->width * u) / resX) + ((this->height * v) / resY); }

        Vector width;
        Vector height;
    };
}
