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
    class Plane: public Hittable {
    public:
        Plane(): Hittable(), normal(Vector()) {}
        Plane(const Color &color, const Vector &normal, const Point &origin):
            Hittable(origin, color), normal(normal) {}

        __device__ bool hits(const Ray3D &ray, Point &hPoint, int) const
        {
            Vector origin = ray.origin;
            double a = ray.direction.dot(this->normal);

            // The case where the ray is parallel to the plane
            if (a == 0)
                return false;
            // The case where the ray and the plane will intersect
            double b = Vector(this->origin - ray.origin).dot(this->normal) / ray.direction.dot(normal);
            hPoint = Point(ray.origin + (ray.direction * b));
            return b >= 0;
        }
        __device__ void transform(const Vector &) {}
        __device__ void rotate(const Vector &) {}

        __device__ Vector getNormal(const Point &lightOrigin) const
        {
            if ((Vector(this->origin + this->normal) - lightOrigin).length() > (Vector(this->origin - this->normal) - lightOrigin).length())
                return this->normal * -1;
            else
                return this->normal;
        }

    private:
        Vector normal;
    };
}
