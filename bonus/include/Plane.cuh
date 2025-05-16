/*
** EPITECH PROJECT, 2025
** raytracer
** File description:
** Shpere
*/

#pragma once

#include "Hittable.cuh"
#include "Vector.cuh"

namespace rt
{
    class Plane: public Hittable {
    public:
        Plane(): Hittable(), normal() {}
        Plane(const Color &color, const Vector &normal, const Point &origin):
            Hittable(origin, color), normal(normal) {}

            __device__ bool hits(const Ray &ray, Point &hPoint, int) const
            {
                Vector origin = ray.origin;
                double a = ray.direction.dot(this->normal);

                if (a == 0)
                    return false;
                double b = Vector(this->origin - ray.origin).dot(this->normal) / ray.direction.dot(normal);
                hPoint = Point(ray.origin + (ray.direction * b));
                return b >= 0;
            }
            void transform(const Vector &) {}
            void rotate(const Vector &axis, double angle)
            { this->normal = this->normal.rotate(axis, angle); }

            __device__ Vector getNormal(const Point &) const
            { return this->normal; }
    private:
        Vector normal;
    };
}
