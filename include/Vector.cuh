/*
** EPITECH PROJECT, 2025
** raytracer
** File description:
** Vector3D
*/

#pragma once

#include <cmath>
#include "IAObject.cuh"

#define TO_DEGREE(var) (var * 180 / M_PI)
#define TO_RADIAN(var) (var * M_PI / 180)

namespace rt
{
    class Vector: virtual public AObject {
    public:
        __host__ __device__ Vector(): AObject() {}
        __host__ __device__ Vector(AObject const &obj): AObject(obj) {}
        __host__ __device__ Vector(double x, double y, double z): AObject(x, y, z) {}
        // __host__ __device__ ~Vector() override {};

        __host__ __device__ Vector round() const
        { return Vector(std::round(this->x), std::round(this->y), std::round(this->z)); }

        __host__ __device__ double length() const
        { return std::sqrt(std::pow(this->x, 2) + std::pow(this->y, 2) + std::pow(this->z, 2)); }

        __host__ __device__ double dot(Vector const &var) const
        { return (this->x * var.x) + (this->y * var.y) + (this->z * var.z); }

        __host__ __device__ Vector normalize()
        { return *this / this->length(); }

        __host__ __device__ double getIncidence(const Vector &shadowVec) const
        { return TO_DEGREE(std::acos(this->dot(shadowVec) / (this->length() * shadowVec.length()))); }

        __host__ __device__ OP(+, Vector, AObject) { return Vector(this->x + var.x, this->y + var.y, this->z + var.z); }
        __host__ __device__ OP(-, Vector, AObject) { return Vector(this->x - var.x, this->y - var.y, this->z - var.z); }
        __host__ __device__ OP(*, Vector, AObject) { return Vector(this->x * var.x, this->y * var.y, this->z * var.z); }
        __host__ __device__ OP(/, Vector, AObject) { return Vector(this->x / var.x, this->y / var.y, this->z / var.z); }
        __host__ __device__ OP(*, Vector, double) { return Vector(this->x * var, this->y * var, this->z * var); }
        __host__ __device__ OP(/, Vector, double) { return Vector(this->x / var, this->y / var, this->z / var); }
        __host__ __device__ OP(==, bool, Vector) { return (this->x == var.x && this->y == var.y && this->z == var.z); }
        __host__ __device__ OP(!=, bool, Vector) { return !(*this == var); }
    };
}
