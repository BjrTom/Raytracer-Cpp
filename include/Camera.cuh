/*
** EPITECH PROJECT, 2025
** raytracer
** File description:
** Camera
*/

#pragma once

#include "Screen3D.cuh"
#include "Point.cuh"
#include "Ray.cuh"

namespace rt
{
    class Camera {
    public:
        Camera(const Point &origin, const Screen3D &screen):
            origin(origin), screen(screen) {}

        __device__ Ray ray(double u, double v)
        { return Ray(this->origin, Vector(this->screen.pointAt(u, v) - this->origin)); }

        Point origin;
        Screen3D screen;
    };
}
