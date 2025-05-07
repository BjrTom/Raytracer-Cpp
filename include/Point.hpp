/*
** EPITECH PROJECT, 2025
** raytracer
** File description:
** Point3D
*/

#pragma once

#include "IAObject.hpp"

namespace rt
{
    class Point: virtual public AObject {
    public:
        Point(): AObject() {}
        Point(AObject const &obj): AObject(obj) {}
        Point(double x, double y, double z) : AObject(x, y, z) {}
        ~Point() override {};

        OP(+, Point, AObject) { return Point(this->x + var.x, this->y + var.y, this->z + var.z); }
        OP(-, Point, AObject) { return Point(this->x - var.x, this->y - var.y, this->z - var.z); }
        OP(*, Point, AObject) { return Point(this->x * var.x, this->y * var.y, this->z * var.z); }
        OP(/, Point, AObject) { return Point(this->x / var.x, this->y / var.y, this->z / var.z); }

        OP(*, Point, double) { return Point(this->x * var, this->y * var, this->z * var); }
        OP(/, Point, double) { return Point(this->x / var, this->y / var, this->z / var); }
    };
};
