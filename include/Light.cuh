/*
** EPITECH PROJECT, 2025
** raytracer
** File description:
** Light
*/

#pragma once

#include "IAObject3D.cuh"

namespace rt
{
    class LightSource: public AObject3D {
    public:
        LightSource(): AObject3D(), brightness(0) {}
        LightSource(const Point &origin, const Color &color, float brightness):
            AObject3D(origin, color), brightness(brightness) {}

        void transform(const Vector &) {}
        void rotate(const Vector &) {}

        double brightness;
    };
}
