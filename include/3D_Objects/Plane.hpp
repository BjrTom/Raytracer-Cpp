/*
** EPITECH PROJECT, 2025
** raytracer
** File description:
** Shpere
*/

#pragma once

#include "Ray.hpp"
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

        bool hits(const Ray &ray, Point &hPoint, int) const override
        {
            Vector origin = ray.origin;

            double a = ray.direction.dot(this->normal);

            if (a == 0)
                return false;
            double b = Vector(this->origin - ray.origin).dot(this->normal) / ray.direction.dot(normal);
            hPoint = (Point)(ray.origin + (ray.direction * b));
            return b >= 0;
        }
        void transform(const Vector &) override {}

        Vector getNormal(const Point &) const override
        { return this->normal; }

        void rotate(const Vector &axis, double angle) override
        { this->normal = this->normal.rotate(axis, angle); }

        Vector normal;
    };
}
