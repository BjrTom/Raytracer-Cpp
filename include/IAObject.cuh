/*
** EPITECH PROJECT, 2025
** raytracer
** File description:
** IAObject3D
*/

#pragma once

#define OP(sign, ret, type) ret operator sign(const type &var) const
#define OPEQ(sign, ret, type) ret &operator sign(const type & var)

namespace rt
{
    // class IObject {
    // protected:
    //     virtual __host__ __device__ ~IObject() = default;
    // };

    class AObject {
    protected:
        __host__ __device__ AObject(): x(0), y(0), z(0) {}
        __host__ __device__ AObject(AObject const &obj): x(obj.x), y(obj.y), z(obj.z) {}
        __host__ __device__ AObject(double x, double y, double z): x(x), y(y), z(z) {}
    public:
        __host__ __device__ OPEQ(+=, AObject, AObject) { this->x += var.x; this->y += var.y; this->z += var.z; return *this; }
        __host__ __device__ OPEQ(-=, AObject, AObject) { this->x -= var.x; this->y -= var.y; this->z -= var.z; return *this; }
        __host__ __device__ OPEQ(*=, AObject, AObject) { this->x *= var.x; this->y *= var.y; this->z *= var.z; return *this; }
        __host__ __device__ OPEQ(/=, AObject, AObject) { this->x /= var.x; this->y /= var.y; this->z /= var.z; return *this; }

        __host__ __device__ OPEQ(*=, AObject, double) { this->x *= var; this->y *= var; this->z *= var; return *this; }
        __host__ __device__ OPEQ(/=, AObject, double) { this->x /= var; this->y /= var; this->z /= var; return *this; }

        double x;
        double y;
        double z;
    };
}
