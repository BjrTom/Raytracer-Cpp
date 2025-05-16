/*
** EPITECH PROJECT, 2025
** raytracer
** File description:
** Rectangle
*/

#pragma once

#include "IAObject3D.hpp"
#include "Hittable.hpp"
#include "Ray.hpp"

namespace rt
{
    class Rectangle: virtual public Hittable  {
    public:
        Rectangle(): Hittable() {}
        Rectangle(const Point &origin, const Vector &width, const Vector &height,
            const Color &color): Hittable (origin, color), width(width), height(height) {}
        ~Rectangle() override {}

        bool hits(const Ray &ray, Point &hPoint, int) const override 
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
        void transform(const Vector &) override {}
        void rotate(const Vector &, double) override {}
        Vector getNormal(const Point &) const 
        { return width.cross(height).normalize(); }

        Vector width;
        Vector height;
    };
}
