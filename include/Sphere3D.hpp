/*
** EPITECH PROJECT, 2025
** raytracer
** File description:
** Shpere
*/

#pragma once

#include "Hittable.hpp"

namespace rt
{
    class Sphere3D: virtual public Hittable {
    public:
        Sphere3D(const Point &origin, const double &radius, const Color &color):
            Hittable(origin, color), radius(radius) {}
        ~Sphere3D() = default;

        bool hits(const Ray3D &ray, Point &hPoint, int racine) const override;
        void transform(const Vector &) override {}
        void rotate(const Vector &) override {}

        Vector getNormal(const Point &hPoint) const override
        { return hPoint - this->origin; }

        double radius;
    };
}
