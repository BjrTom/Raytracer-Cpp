/*
** EPITECH PROJECT, 2025
** raytracer
** File description:
** IAObject3D
*/

#pragma once

#include <array>
#include "Point.cuh"
#include "Vector.cuh"
#include "Color.cuh"

namespace rt
{
    class Ray;

    class IObject3D {
    public:
        virtual ~IObject3D() = default;
        virtual __device__ Point hits(const Ray &ray, int racine) const = 0;
        virtual void translate(const Vector &translation) = 0;
        virtual void transform(const Vector &transformation) = 0;
        virtual void rotate(const Vector &rotation) = 0;
    };

    class AObject3D: virtual public IObject3D {
    protected:
        __device__ AObject3D(): origin(Point()), color(0, 0, 0) {}
        AObject3D(const Point &origin, const Color &color = {0, 0, 0}):
            origin(origin), color(color) {}
        ~AObject3D() override {}
    public:
        void translate(const Vector &var) override { this->origin += var; }

        Point origin;
        Color color;
    };
}
