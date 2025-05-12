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
    class Ray3D;

    // class IObject3D {
    // public:
    //     virtual ~IObject3D() = default;
    //     virtual void translate(const Vector &translation) = 0;
    //     virtual void transform(const Vector &transformation) = 0;
    //     virtual void rotate(const Vector &rotation) = 0;

    //     virtual __device__ Color getColor() const = 0;
    //     virtual __device__ Point getOrigin() const = 0;
    // };

    class AObject3D {
    protected:
        AObject3D(): origin(Point()), color(0, 0, 0) {}
        AObject3D(const Point &origin, const Color &color = {0, 0, 0}):
            origin(origin), color(color) {}
        // ~AObject3D() override {}

        Point origin;
        Color color;
        // Point center;

    public:
        void translate(const Vector &var) { this->origin += var; }
        // void rotate(const Vector &rotation) {}
        // void transform(const Vector &transformation) {}
        __device__ Point getOrigin() const { return this->origin; }
        __device__ Color getColor() const { return this->color; }
    };
}
