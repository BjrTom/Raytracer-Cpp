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
    class Ray {
    public:
        Ray(const Point &origin, const Vector &direction):
            origin(origin), direction(direction) {}

        Point origin;
        Vector direction;
    };
}
