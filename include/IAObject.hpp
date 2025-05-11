/*
** EPITECH PROJECT, 2025
** raytracer
** File description:
** IAObject
*/
#pragma once

#include <iostream>

#define OP(sign, ret, type) ret operator sign(const type &var) const
#define OPEQ(sign, ret, type) ret &operator sign(const type &var)

namespace rt
{
    class IObject {
    protected:
        virtual ~IObject() = default;
    };

    class AObject: virtual public IObject {
    protected:
        AObject(): x(0), y(0), z(0) {}
        AObject(AObject const &obj): x(obj.x), y(obj.y), z(obj.z) {}
        AObject(double x, double y, double z): x(x), y(y), z(z) {}
    public:
        AObject round() const;

        OPEQ(+=, AObject, AObject) { this->x += var.x; this->y += var.y; this->z += var.z; return *this; }
        OPEQ(-=, AObject, AObject) { this->x -= var.x; this->y -= var.y; this->z -= var.z; return *this; }
        OPEQ(*=, AObject, AObject) { this->x *= var.x; this->y *= var.y; this->z *= var.z; return *this; }
        OPEQ(/=, AObject, AObject) { this->x /= var.x; this->y /= var.y; this->z /= var.z; return *this; }
        OPEQ(=, AObject, AObject) { this->x = var.x; this->y = var.y; this->z = var.z; return *this; }

        OPEQ(*=, AObject, double) { this->x *= var; this->y *= var; this->z *= var; return *this; }
        OPEQ(/=, AObject, double) { this->x /= var; this->y /= var; this->z /= var; return *this; }

        OP(==, bool, AObject) { return (this->x == var.x && this->y == var.y && this->z == var.z); }
        OP(!=, bool, AObject) { return !(*this == var); }

        friend std::ostream &operator<<(std::ostream &stream, const rt::AObject &obj)
        { return stream << obj.x << ", " << obj.y << ", " <<  obj.z; }

        double x;
        double y;
        double z;
    };
}

