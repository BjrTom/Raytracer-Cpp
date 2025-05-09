/*
** EPITECH PROJECT, 2025
** raytracer
** File description:
** Point3D
*/

#pragma once

#include <cmath>

#include "IAObject.hpp"

namespace rt
{
    class Point: virtual public AObject {
    public:
        Point(): AObject() {}
        Point(AObject const &obj): AObject(obj) {}
        Point(double x, double y, double z) : AObject(x, y, z) {}
        ~Point() override {};

        Point round() const
        { return Point(std::round(this->x), std::round(this->y), std::round(this->z)); }

        bool isZero() const
        { return (this->x == 0 and this->y == 0 and this->z == 0); }

        OP(+, Point, AObject) { return Point(this->x + var.x, this->y + var.y, this->z + var.z); }
        OP(-, Point, AObject) { return Point(this->x - var.x, this->y - var.y, this->z - var.z); }
        OP(*, Point, AObject) { return Point(this->x * var.x, this->y * var.y, this->z * var.z); }
        OP(/, Point, AObject) { return Point(this->x / var.x, this->y / var.y, this->z / var.z); }

        OP(*, Point, double) { return Point(this->x * var, this->y * var, this->z * var); }
        OP(/, Point, double) { return Point(this->x / var, this->y / var, this->z / var); }

        OP(==, bool, Point) { return (this->x == var.x && this->y == var.y && this->z == var.z); }
        OP(!=, bool, Point) { return !(*this == var); }
    };
};
