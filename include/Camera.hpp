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
        Camera(): origin(), screen() {}
        Camera(const Point &origin, const Screen3D &screen):
            origin(origin), screen(screen) {}

        Ray3D ray(double u, double v, double width, double height) const
        { return Ray3D(this->origin, Vector(this->screen.pointAt(u, v, width, height) - this->origin)); }

        void rotate(const Vector &axis, double angle)
        { this->screen.rotate(axis, angle); }

        Point origin;
        Screen3D screen;
        double fov;
    };
}