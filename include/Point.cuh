/*
** EPITECH PROJECT, 2025
** raytracer
** File description:
** Point3D
*/

#pragma once

#include <cmath>

#include "IAObject.cuh"

namespace rt
{
    class Point: virtual public AObject {
    public:
        __host__ __device__ Point(): AObject() {}
        __host__ __device__ Point(AObject const &obj): AObject(obj) {}
        __host__ __device__ Point(double x, double y, double z): AObject(x, y, z) {}
        // __host__ __device__ ~Point() override {};

        __host__ __device__ Point round() const
        { return Point(std::round(this->x), std::round(this->y), std::round(this->z)); }

        __host__ __device__ bool isZero() const
        { return (this->x == 0 and this->y == 0 and this->z == 0); }

        __host__ __device__ OP(+, Point, AObject) { return Point(this->x + var.x, this->y + var.y, this->z + var.z); }
        __host__ __device__ OP(-, Point, AObject) { return Point(this->x - var.x, this->y - var.y, this->z - var.z); }
        __host__ __device__ OP(*, Point, AObject) { return Point(this->x * var.x, this->y * var.y, this->z * var.z); }
        __host__ __device__ OP(/, Point, AObject) { return Point(this->x / var.x, this->y / var.y, this->z / var.z); }

        __host__ __device__ OP(*, Point, double) { return Point(this->x * var, this->y * var, this->z * var); }
        __host__ __device__ OP(/, Point, double) { return Point(this->x / var, this->y / var, this->z / var); }

        __host__ __device__ OP(==, bool, Point) { return (this->x == var.x && this->y == var.y && this->z == var.z); }
        __host__ __device__ OP(!=, bool, Point) { return !(*this == var); }
    };
};
