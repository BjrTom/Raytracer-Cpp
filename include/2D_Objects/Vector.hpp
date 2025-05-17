/*
** EPITECH PROJECT, 2025
** raytracer
** File description:
** Vector3D
*/

#pragma once

#include <cmath>
#include "IAObject.hpp"

#define TO_DEGREE(var) (var * 180 / M_PI)
#define TO_RADIAN(var) (var * M_PI / 180)

namespace rt
{
    class Vector: virtual public AObject {
    public:
        Vector(): AObject() {}
        Vector(AObject const &obj): AObject(obj) {}
        Vector(double x, double y, double z): AObject(x, y, z) {}
        ~Vector() override {};

        Vector round() const
        { return Vector(std::round(this->x), std::round(this->y), std::round(this->z)); }

        double length() const
        { return std::sqrt(std::pow(this->x, 2) + std::pow(this->y, 2) + std::pow(this->z, 2)); }

        double lengthSquared() const
        { return std::pow(this->x, 2) + std::pow(this->y, 2) + std::pow(this->z, 2); }

        double dot(Vector const &var) const
        { return (this->x * var.x) + (this->y * var.y) + (this->z * var.z); }

        Vector projectionOn(Vector const &v) const
        { return v * (this->dot(v) / v.lengthSquared()); }

        Vector normalize() const
        { return *this / this->length(); }

        double getIncidence(const Vector &shadowVec) const
        { return TO_DEGREE(std::acos(this->dot(shadowVec) / (this->length() * shadowVec.length()))); }

        Vector cross(const Vector &var) const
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
        
        OP(+, Vector, AObject) { return Vector(this->x + var.x, this->y + var.y, this->z + var.z); }
        OP(-, Vector, AObject) { return Vector(this->x - var.x, this->y - var.y, this->z - var.z); }
        OP(*, Vector, AObject) { return Vector(this->x * var.x, this->y * var.y, this->z * var.z); }
        OP(/, Vector, AObject) { return Vector(this->x / var.x, this->y / var.y, this->z / var.z); }

        OP(*, Vector, double) { return Vector(this->x * var, this->y * var, this->z * var); }
        OP(/, Vector, double) { return Vector(this->x / var, this->y / var, this->z / var); }

        OP(==, bool, Vector) { return (this->x == var.x && this->y == var.y && this->z == var.z); }
        OP(!=, bool, Vector) { return !(*this == var); }
    };
}
