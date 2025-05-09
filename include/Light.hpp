/*
** EPITECH PROJECT, 2025
** raytracer
** File description:
** Light
*/

#pragma once

#include "IAObject3D.hpp"

namespace rt
{
    class LightSource: virtual public AObject3D {
    public:
        LightSource(const Point &origin, const Color &color, float brightness):
            AObject3D(origin, color), brightness(brightness) {}

        bool hits(const Ray3D &, Point &, int) const override { return false; }
        void transform(const Vector &) override {}
        void rotate(const Vector &) override {}

        float brightness;
    };
}
