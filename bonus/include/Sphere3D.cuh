/*
** EPITECH PROJECT, 2025
** raytracer
** File description:
** Shpere
*/

#pragma once

#include <cmath>
#include "Ray3D.cuh"
#include "Hittable.cuh"

namespace rt
{
    class Sphere3D: public Hittable {
    public:
        Sphere3D(): Hittable(), radius(0) {}
        Sphere3D(const Point &origin, const double &radius, const Color &color):
            Hittable(origin, color), radius(radius) {}

        __device__ bool hits(const Ray3D &ray, Point &hPoint, int racine) const
        {
            Vector N = this->origin - ray.origin;

            double a = ray.direction.dot(ray.direction);
            double b = ray.direction.dot(N) * -2;
            double c = N.dot(N) - std::pow(this->radius, 2);

            double delta = std::pow(b, 2) - 4 * a * c;

            if (delta >= 0) {
                double k = (-b + (racine == 1 ? std::sqrt(delta) : -std::sqrt(delta))) / (2 * a);
                hPoint = (Point)(ray.origin + (ray.direction * k));
                return true;
            }
            return false;
        }

        __device__ Vector getNormal(const Point &hPoint) const
        { return hPoint - this->origin; }

        __device__ __host__ void transform(const Vector &) {}

        __device__ __host__ void rotate(const Vector &) {}

    private:
        double radius;
    };
}
