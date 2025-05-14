/*
** EPITECH PROJECT, 2025
** raytracer
** File description:
** Shpere
*/

#pragma once

#include "Ray3D.hpp"
#include "Hittable.hpp"
#include "Vector.hpp"

namespace rt
{
    class Plane: virtual public Hittable {
    public:
        Plane(): Hittable(), normal() {}
        Plane(const Color &color, const Vector &normal, const Point &origin):
            Hittable(origin, color), normal(normal) {}
        ~Plane() = default;

        bool hits(const Ray3D &ray, Point &hPoint, int) const;
        void transform(const Vector &) override {}
        void rotate(const Vector &) override {}

        Vector getNormal(const Point &lightOrigin) const
        {
            if ((Vector(this->origin + this->normal) - lightOrigin).length() > (Vector(this->origin - this->normal) - lightOrigin).length())
                return this->normal * -1;
            else
                return this->normal;
        }

        Vector normal;
    };
}
