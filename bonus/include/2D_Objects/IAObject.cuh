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
#include <ostream>

namespace rt
{
    class AObject {
    protected:
        __device__ __host__ AObject(): x(0), y(0), z(0) {}
        __device__ __host__ AObject(const AObject &obj): x(obj.x), y(obj.y), z(obj.z) {}
        __device__ __host__ AObject(double x, double y, double z): x(x), y(y), z(z) {}

    public:
        __device__ __host__ OPEQ(+=, AObject, AObject) { this->x += var.x; this->y += var.y; this->z += var.z; return *this; }
        __device__ __host__ OPEQ(-=, AObject, AObject) { this->x -= var.x; this->y -= var.y; this->z -= var.z; return *this; }
        __device__ __host__ OPEQ(*=, AObject, AObject) { this->x *= var.x; this->y *= var.y; this->z *= var.z; return *this; }
        __device__ __host__ OPEQ(/=, AObject, AObject) { this->x /= var.x; this->y /= var.y; this->z /= var.z; return *this; }
        __device__ __host__ OPEQ(=, AObject, AObject) { this->x = var.x; this->y = var.y; this->z = var.z; return *this; }

        __device__ __host__ OPEQ(*=, AObject, double) { this->x *= var; this->y *= var; this->z *= var; return *this; }
        __device__ __host__ OPEQ(/=, AObject, double) { this->x /= var; this->y /= var; this->z /= var; return *this; }

        __device__ __host__ OP(==, bool, AObject) { return (this->x == var.x && this->y == var.y && this->z == var.z); }
        __device__ __host__ OP(!=, bool, AObject) { return !(*this == var); }

        friend std::ostream &operator<<(std::ostream &stream, const rt::AObject &obj)
        { return stream << obj.x << " " << obj.y << " " << obj.z; }

        double x;
        double y;
        double z;
    };
}
