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
    class LightSource final : virtual public AObject3D {
    public:
        LightSource(const Point &origin, const Color &color, const float brightness):
            AObject3D(origin, color), brightness(brightness) {}

        void transform(const Vector &) override {}
        void rotate(const Vector &) override {}

        float brightness;
    };
}
