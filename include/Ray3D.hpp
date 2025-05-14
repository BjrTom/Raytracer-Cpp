/*
** EPITECH PROJECT, 2025
** raytracer
** File description:
** Ray
*/

#pragma once

#include "IAObject3D.hpp"
#include "Vector.hpp"

namespace rt
{
    class Ray3D: virtual public AObject3D {
    public:
        Ray3D(): AObject3D() {}
        Ray3D(const Point &origin, const Vector &direction):
            AObject3D(origin), direction(direction) {}
        Ray3D(const Ray3D &ray):
            AObject3D(ray.getOrigin()), direction(ray.direction) {}
        ~Ray3D() override {}

        void transform(const Vector &) override {}
        void rotate(const Vector &, double) override {}

        Vector direction;
    };
}
