/*
** EPITECH PROJECT, 2025
** raytracer
** File description:
** Camera
*/

#pragma once

#include "Screen.cuh"
#include "Point.cuh"
#include "Ray.cuh"

namespace rt
{
    class Camera: public AObject3D {
    public:
        Camera(): AObject3D(), screen() {}
        Camera(const Point &origin, const Screen &screen):
            AObject3D(origin), screen(screen) {}

        __device__ Ray ray(double u, double v) const
        { return Ray(this->origin, this->screen.pointAt(u, v) - this->origin); }

        void translate(const Vector &var)
        {
            this->origin += var;
            this->screen.translate(var);
        }
        void rotate(const Vector &axis, double angle)
        { this->screen.rotate(this->origin, axis, angle); }
        void transform(const Vector &var)
        { this->screen.transform(var); }

        Screen screen;
    };
}
