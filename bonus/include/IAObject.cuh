/*
** EPITECH PROJECT, 2025
** raytracer
** File description:
** IAObject
*/

#pragma once

#define OP(sign, ret, type) ret operator sign(const type &var) const
#define OPEQ(sign, ret, type) ret &operator sign(const type &var)

#include <cmath>

namespace rt
{
    // class IObject {
    // protected:
    //     virtual ~IObject() = default;
    // };

    class AObject {
    protected:
        __device__ __host__ AObject(): x(0), y(0), z(0) {}
        __device__ __host__ AObject(AObject const &obj): x(obj.x), y(obj.y), z(obj.z) {}
        __device__ __host__ AObject(double x, double y, double z): x(x), y(y), z(z) {}

    public:
        AObject round() const
        { return AObject(std::round(this->x), std::round(this->y), std::round(this->z)); }

        __device__ __host__ OPEQ(+=, AObject, AObject) { this->x += var.x; this->y += var.y; this->z += var.z; return *this; }
        __device__ __host__ OPEQ(-=, AObject, AObject) { this->x -= var.x; this->y -= var.y; this->z -= var.z; return *this; }
        __device__ __host__ OPEQ(*=, AObject, AObject) { this->x *= var.x; this->y *= var.y; this->z *= var.z; return *this; }
        __device__ __host__ OPEQ(/=, AObject, AObject) { this->x /= var.x; this->y /= var.y; this->z /= var.z; return *this; }
        __device__ __host__ OPEQ(=, AObject, AObject) { this->x = var.x; this->y = var.y; this->z = var.z; return *this; }

        __device__ __host__ OPEQ(*=, AObject, double) { this->x *= var; this->y *= var; this->z *= var; return *this; }
        __device__ __host__ OPEQ(/=, AObject, double) { this->x /= var; this->y /= var; this->z /= var; return *this; }

        __device__ __host__ OP(==, bool, AObject) { return (this->x == var.x && this->y == var.y && this->z == var.z); }
        __device__ __host__ OP(!=, bool, AObject) { return !(*this == var); }

        double x;
        double y;
        double z;
    };
}
