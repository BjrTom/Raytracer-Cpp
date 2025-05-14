/*
** EPITECH PROJECT, 2025
** raytracer
** File description:
** Camera
*/

#pragma once

#include "Screen.hpp"
#include "Point.hpp"
#include "Ray.hpp"

namespace rt
{
    class Camera {
    public:
        Camera(): origin(), screen() {}
        Camera(const Point &origin, const Screen &screen):
            origin(origin), screen(screen) {}

        Ray ray(double u, double v, double width, double height) const
        { return Ray(this->origin, Vector(this->screen.pointAt(u, v, width, height) - this->origin)); }

        void rotate(const Vector &axis, double angle)
        { this->screen.rotate(this->origin, axis, angle); }

        Point origin;
        Screen screen;
        double fov;
    };
}
