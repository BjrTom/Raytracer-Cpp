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

        Point hits(const Ray3D &ray, int racine) const override;
        void transform(const Vector &) override {}
        void rotate(const Vector &) override {}

        double radius;
    private:
        double discriminant(const double &a, const double &b, const double &c) const;
        double racinesPos(const double &a, const double &b, const double &c) const;
        double racinesNeg(const double &a, const double &b, const double &c) const;
    };
    __global__ Point hits(const Sphere3D &s, const Ray3D &ray, int racine);
}
