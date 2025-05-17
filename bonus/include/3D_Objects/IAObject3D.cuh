/*
** EPITECH PROJECT, 2025
** raytracer
** File description:
** IAObject3D
*/

#pragma once

#include "Point.cuh"
#include "Vector.cuh"
#include "Color.cuh"

namespace rt
{
    class AObject3D {
    protected:
        AObject3D(): origin(), color() {}
        AObject3D(const Point &origin, const Color &color = {}):
            origin(origin), color(color) {}


    public:
        void translate(const Vector &var) { this->origin += var; }
        Point origin;
        Color color;
    };
}
