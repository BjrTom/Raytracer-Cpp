/*
** EPITECH PROJECT, 2025
** raytracer
** File description:
** Rectangle3D
*/

#pragma once

#include "IAObject3D.hpp"

namespace rt
{
    class Screen: virtual public AObject3D {
    public:
        Screen(): AObject3D() {}
        Screen(const Point &origin, const Vector &width, const Vector &height):
            AObject3D(origin), width(width), height(height) {}
        ~Screen() override {}

        void transform(const Vector &) override {}
        void rotate(const Vector &, double) override {}
        void rotate(const Point &camOrigin, const Vector &axis, double angle)
        {
            Vector screenDir = Vector(this->origin - camOrigin).rotate(axis, angle);

            this->width = this->width.rotate(axis, angle);
            this->height = this->height.rotate(axis, angle);
            this->origin = camOrigin + screenDir;
        }

        Point pointAt(double u, double v, double resX, double resY) const
        { return this->origin + ((this->width * u) / resX) + ((this->height * v) / resY); }

        Vector width;
        Vector height;
    };
}
