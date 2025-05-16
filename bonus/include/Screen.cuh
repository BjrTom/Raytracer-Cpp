/*
** EPITECH PROJECT, 2025
** raytracer
** File description:
** Rectangle
*/

#pragma once

#include "IAObject3D.cuh"

namespace rt
{
    class Screen: public AObject3D {
    public:
        Screen(): AObject3D(), width(), height() {}
        Screen(const Point &origin, const Vector &width, const Vector &height):
            AObject3D(origin), width(width), height(height) {}

            void transform(const Vector &) {}
            void rotate(const Point &camOrigin, const Vector &axis, double angle)
            {
                Vector screenDir = Vector(this->origin - camOrigin).rotate(axis, angle);

                this->width = this->width.rotate(axis, angle);
                this->height = this->height.rotate(axis, angle);
                this->origin = camOrigin + screenDir;
            }

            __device__ __host__ Vector pointAt(double u, double v) const
            { return this->origin + ((this->width * u) / width.length()) + ((this->height * v) / height.length()); }

        Vector width;
        Vector height;
    };
}
