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
    class PointLight: public AObject3D {
    public:
        PointLight(): AObject3D(), brightness() {}
        PointLight(const Point &origin, const Color &color, float brightness):
            AObject3D(origin, color), brightness(brightness) {}

        void transform(const Vector &) {}
        void rotate(const Vector &) {}

        float brightness;
    };
}
