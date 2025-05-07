/*
** EPITECH PROJECT, 2025
** raytracer
** File description:
** Shpere
*/

#pragma once

#include "Ray3D.hpp"

namespace rt
{
    class Sphere3D: virtual public AObject3D {
    public:
        Sphere3D(const Point &origin, const double &radius, const Color &color):
            AObject3D(origin, color), radius(radius) {}
        ~Sphere3D() = default;

        bool hits(const Ray3D &) const override;
        void transform(const Vector &) override {}
        void rotate(const Vector &) override {}

        double radius;
    };
}
