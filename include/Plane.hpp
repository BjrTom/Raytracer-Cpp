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
    class Plane: virtual public AObject3D {
    public:
    /*
    Plane::Plane (Vect normalValue, double distanceValue, Colour ColourValue) {
        normal = normalValue;
        distance = distanceValue;
        colour = ColourValue;
    }
    */
        Plane(const Color &color, const Vector &normal, const Point &origin):
            AObject3D(origin, color), normal(normal) {}
        ~Plane() = default;

        bool hits(const Ray3D &ray, Point &hPoint, int) const;
        void transform(const Vector &) override {}
        void rotate(const Vector &) override {}

        Vector normal;
    private:
    };
}
