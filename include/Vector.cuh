/*
** EPITECH PROJECT, 2025
** raytracer
** File description:
** Vector3D
*/

#pragma once

#include <cmath>
#include "IAObject.cuh"

namespace rt
{
    class Vector: virtual public AObject {
    public:
        __host__ __device__ Vector(): AObject() {}
        __host__ __device__ Vector(AObject const &obj): AObject(obj) {}
        __host__ __device__ Vector(double x, double y, double z): AObject(x, y, z) {}
        // ~Vector() override {};

        __host__ __device__ double length() const
        { return std::sqrt(std::pow(this->x, 2) + std::pow(this->y, 2) + std::pow(this->z, 2)); }

        __host__ __device__ double dot(Vector const &var) const
        { return (this->x * var.x) + (this->y * var.y) + (this->z * var.z); }

        __host__ __device__ Vector normalize()
        { return *this / this->length(); }

        __host__ __device__ OP(+, Vector, AObject) { return Vector(this->x + var.x, this->y + var.y, this->z + var.z); }
        __host__ __device__ OP(-, Vector, AObject) { return Vector(this->x - var.x, this->y - var.y, this->z - var.z); }
        __host__ __device__ OP(*, Vector, AObject) { return Vector(this->x * var.x, this->y * var.y, this->z * var.z); }
        __host__ __device__ OP(/, Vector, AObject) { return Vector(this->x / var.x, this->y / var.y, this->z / var.z); }

        __host__ __device__ OP(*, Vector, double) { return Vector(this->x * var, this->y * var, this->z * var); }
        __host__ __device__ OP(/, Vector, double) { return Vector(this->x / var, this->y / var, this->z / var); }
    };
}
