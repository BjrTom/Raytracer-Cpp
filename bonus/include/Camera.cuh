/*
** EPITECH PROJECT, 2025
** raytracer
** File description:
** Camera
*/

#pragma once

#include "Screen3D.cuh"
#include "Point.cuh"
#include "Ray3D.cuh"

namespace rt
{
    class Camera {
    public:
        Camera(): origin(Point()), screen(Screen3D()) {}
        Camera(const Point &origin, const Screen3D &screen):
            origin(origin), screen(screen) {}

        __device__ Ray3D ray(double u, double v, double width, double height) const
        { return Ray3D(this->origin, Vector(this->screen.pointAt(u, v, width, height) - this->origin)); }

        Point origin;
        Screen3D screen;
    };
}
