/*
** EPITECH PROJECT, 2025
** raytracer
** File description:
** Point3D
*/

#pragma once

#include <cmath>
#include "Vector.cuh"
#include "IAObject.cuh"

namespace rt
{
    class Point: public AObject {
    public:
        __device__ __host__ Point(): AObject() {}
        __device__ __host__ Point(AObject const &obj): AObject(obj) {}
        __device__ __host__ Point(double x, double y, double z): AObject(x, y, z) {}

        __device__ Point round() const
        { return Point(std::round(this->x), std::round(this->y), std::round(this->z)); }

        __device__ bool isZero() const
        { return (this->x == 0 and this->y == 0 and this->z == 0); }

        Point rotate(const Point &center, const Vector &axis, double angle)
        { return center + Vector(*this - center).rotate(axis, angle); };

        __device__ __host__ OP(+, Point, AObject) { return Point(this->x + var.x, this->y + var.y, this->z + var.z); }
        __device__ __host__ OP(-, Point, AObject) { return Point(this->x - var.x, this->y - var.y, this->z - var.z); }
        __device__ __host__ OP(*, Point, AObject) { return Point(this->x * var.x, this->y * var.y, this->z * var.z); }
        __device__ __host__ OP(/, Point, AObject) { return Point(this->x / var.x, this->y / var.y, this->z / var.z); }

        __device__ __host__ OP(*, Point, double) { return Point(this->x * var, this->y * var, this->z * var); }
        __device__ __host__ OP(/, Point, double) { return Point(this->x / var, this->y / var, this->z / var); }

        __device__ __host__ OP(==, bool, Point) { return (this->x == var.x && this->y == var.y && this->z == var.z); }
        __device__ __host__ OP(!=, bool, Point) { return !(*this == var); }
    };
}
