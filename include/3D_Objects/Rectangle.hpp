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
        Rectangle(const Point &origin, const Vector &width, const Vector &height,
            const Color &color): Hittable (origin, color), width(width), height(height) {}
        ~Rectangle() override {}

        bool hits(const Ray &ray, Point &hPoint, int) const override 
        {
            Vector normal = this->getNormal(Point()).normalize();
            Vector D = ray.direction.normalize();

            if (D.dot(normal) < 0) {
                double a = (Vector(this->origin - ray.origin).dot(normal)) / (D.dot(normal));
                Point P = ray.origin + D * a;
                Vector originP = P - this->origin;
                if (originP.dot(normal) != 0)
                    return false;
                Vector Q1 = originP.projectionOn(this->width);
                Vector Q2 = originP.projectionOn(this->height);
                if (0 <= Q1.length() && Q1.length() <= this->width.length()
                 && 0 <= Q2.length() && Q2.length() <= this->height.length()) {
                    hPoint = P;
                    return true;
                }
            } 
            return false;
        }
        void transform(const Vector &) override {}
        void rotate(const Vector &, double) override {}
        Vector getNormal(const Point &) const 
        { return this->width.cross(this->height); }

        Vector width;
        Vector height;
    };
}
