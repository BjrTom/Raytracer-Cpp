/*
** EPITECH PROJECT, 2025
** raytracer
** File description:
** Shpere
*/

#pragma once

#include "Ray3D.cuh"
#include "Hittable.cuh"
#include "Vector.cuh"

namespace rt
{
    class Plane: virtual public Hittable {
    public:
        Plane(const Color &color, const Vector &normal, const Point &origin):
            Hittable(origin, color), normal(normal) {}
        ~Plane() = default;

        __device__ bool hits(const Ray3D &ray, Point &hPoint, int) const
        {
            Vector origin = ray.origin;
            double a = ray.direction.dot(this->normal);

            // The case where the ray is parallel to the plane
            if (a == 0)
                return false;
            // The case where the ray and the plane will intersect
            double b = Vector(this->origin - origin).dot(this->normal) / ray.direction.dot(normal);
            // double b = normal.dot(ray.origin + (normal * (Vector(origin).length() * -1)));
            hPoint = Point(origin + (ray.direction * b));
            // return -1 * b / a;
            return b >= 0;
        }
        void transform(const Vector &) override {}
        void rotate(const Vector &) override {}

        __device__ Vector getNormal(const Point &lightOrigin) const
        {
            if ((Vector(this->origin + this->normal) - lightOrigin).length() > (Vector(this->origin) - lightOrigin).length())
                return this->normal * -1;
            else
                return this->normal;
        }

    private:
        Vector normal;
    };
}
