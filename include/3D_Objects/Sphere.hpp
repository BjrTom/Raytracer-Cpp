/*
** EPITECH PROJECT, 2025
** raytracer
** File description:
** Shpere
*/

#pragma once

#include "Ray.hpp"
#include "Hittable.hpp"

namespace rt
{
    class Sphere: virtual public Hittable {
    public:
        Sphere(): Hittable(), radius() {}
        Sphere(const Point &origin, const double &radius, const Color &color):
            Hittable(origin, color), radius(radius) {}
        ~Sphere() override {}

        bool hits(const Ray &ray, Point &hPoint, int racine) const override
        {
            Vector N = this->origin - ray.origin;

            double a = ray.direction.dot(ray.direction);
            double b = ray.direction.dot(N) * -2;
            double c = N.dot(N) - (this->radius * this->radius);

            double delta = std::pow(b, 2) - 4 * a * c;

            if (delta >= 0) {
                double k = (-b + (racine == 1 ? std::sqrt(delta) : -std::sqrt(delta))) / (2 * a);
                hPoint = ray.origin + (ray.direction * k);
                return true;
            }
            return false;
        }

        void transform(const Vector &) override {}
        void rotate(const Vector &, double) override {}

        Vector getNormal(const Point &hPoint) const override
        { return hPoint - this->origin; }

        double radius;
    };
}
