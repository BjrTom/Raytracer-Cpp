/*
** EPITECH PROJECT, 2025
** raytracer
** File description:
** Camera
*/

#pragma once

#include "Screen3D.hpp"
#include "Point.hpp"
#include "Ray3D.hpp"

namespace rt
{
    class Camera {
    public:
        Camera(const Point &origin, const Screen3D &screen):
            origin(origin), screen(screen) {}

        Ray3D ray(const double u, const double v, const double width, const double height) const
        { return {this->origin, Vector(this->screen.pointAt(u, v, width, height) - this->origin)}; }

        Point origin;
        Screen3D screen;
    };
}
