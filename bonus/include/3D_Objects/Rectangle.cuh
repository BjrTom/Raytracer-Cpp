/*
** EPITECH PROJECT, 2025
** raytracer
** File description:
** Rectangle
*/

#pragma once

#include "Hittable.cuh"

namespace rt
{
    class Rectangle: public Hittable  {
    public:
        Rectangle(): Hittable(), width(), height() {}
        Rectangle(const Point &origin, const Vector &width, const Vector &height,
            const Color &color): Hittable (origin, color), width(width), height(height) {}
        ~Rectangle() {}

        __device__ bool hits(const Ray &ray, Point &hPoint, int) const
        {
            Vector normal = getNormal(this->origin);
            double denom = ray.direction.dot(normal);
            if (std::abs(denom) < 1e-6)
            return false;
            double t = Vector(this->origin - ray.origin).dot(normal) / denom;
            if (t < 0)
            return false;
            Point p = ray.origin + ray.direction * t;
            Vector op = p - this->origin;
            double u = op.dot(this->width) / this->width.dot(this->width);
            double v = op.dot(this->height) / this->height.dot(this->height);

            if (u < 0 || u > 1 || v < 0 || v > 1)
            return false;
            hPoint = p;
            return true;
        }

        __device__ Vector getNormal(const Point &) const
        { return width.cross(height).normalize(); }

        void transform(const Vector &) {}
        void rotate(const Vector &, double) {}

        Vector width;
        Vector height;
    };
}
