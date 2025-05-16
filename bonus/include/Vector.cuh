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
    class Vector: public AObject {
    public:
        __device__ __host__ Vector(): AObject() {}
        __device__ __host__ Vector(AObject const &obj): AObject(obj) {}
        __device__ __host__ Vector(double x, double y, double z): AObject(x, y, z) {}

        __device__ Vector round() const
        { return Vector(std::round(this->x), std::round(this->y), std::round(this->z)); }

        __device__ double getIncidence(const Vector &shadowVec) const
        { return TO_DEGREE(std::acos(this->dot(shadowVec) / (this->length() * shadowVec.length()))); }

        __device__ double lengthSquared() const
        { return std::pow(this->x, 2) + std::pow(this->y, 2) + std::pow(this->z, 2); }

        __device__ __host__ double length() const
        { return std::sqrt(std::pow(this->x, 2) + std::pow(this->y, 2) + std::pow(this->z, 2)); }

        __device__ __host__ double dot(Vector const &var) const
        { return (this->x * var.x) + (this->y * var.y) + (this->z * var.z); }

        __device__ __host__ Vector normalize() const
        { return *this / this->length(); }

        __device__ __host__ Vector cross(const Vector &var) const
        {
            return Vector(
                this->y * var.z - this->z * var.y,
                this->z * var.x - this->x * var.z,
                this->x * var.y - this->y * var.x
            );
        }

        Vector rotate(const Vector &axis, double angle) const
        {
            double cosinus = std::cos(angle);
            double sinus = std::sin(angle);
            Vector k = axis.normalize();

            return (*this * cosinus) + (k.cross(*this) * sinus) + (k * (k.dot(*this)) * (1 - cosinus));
        }

        __device__ __host__ OP(+, Vector, AObject) { return Vector(this->x + var.x, this->y + var.y, this->z + var.z); }
        __device__ __host__ OP(-, Vector, AObject) { return Vector(this->x - var.x, this->y - var.y, this->z - var.z); }
        __device__ __host__ OP(*, Vector, AObject) { return Vector(this->x * var.x, this->y * var.y, this->z * var.z); }
        __device__ __host__ OP(/, Vector, AObject) { return Vector(this->x / var.x, this->y / var.y, this->z / var.z); }

        __device__ __host__ OP(*, Vector, double) { return Vector(this->x * var, this->y * var, this->z * var); }
        __device__ __host__ OP(/, Vector, double) { return Vector(this->x / var, this->y / var, this->z / var); }

        __device__ __host__ OP(==, bool, Vector) { return (this->x == var.x && this->y == var.y && this->z == var.z); }
        __device__ __host__ OP(!=, bool, Vector) { return !(*this == var); }
    };
}
