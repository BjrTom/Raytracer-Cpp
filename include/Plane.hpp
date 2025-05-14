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
        Plane(const Color &color, const Vector &normal, const Point &origin):
            Hittable(origin, color), normal(normal) {}
        Plane(const Plane &plane):
            Hittable(plane.getOrigin(), plane.getColor()), normal(plane.getNormal()) {}
        ~Plane() = default;

        bool hits(const Ray3D &ray, Point &hPoint, int) const;
        void transform(const Vector &) override {}

        Vector getNormal(const Point &) const 
        {
            return this->normal; 
        }

        Vector getNormal() const { return this->normal; }

        void rotate(const Vector &axis, double angle) override
        { this->normal = this->normal.rotate(axis, angle); }

    private:
        Vector normal;
    };
}
