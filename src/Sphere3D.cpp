/*
** EPITECH PROJECT, 2025
** raytracer
** File description:
** Shpere
*/

#include <cmath>
#include <iostream>

#include "Sphere3D.hpp"

namespace rt
{
    double discriminant(const double &a, const double &b, const double &c)
    { return std::pow(b, 2) - 4 * a * c; }

    bool Sphere3D::hits(const Ray3D &ray) const
    {
        Vector N = this->origin - ray.origin;

        double a = ray.direction.dot(ray.direction);
        double b = ray.direction.dot(N) * 2;
        double c = N.dot(N) - this->radius * this->radius;

        return discriminant(a, b, c) >= 0;
    }
}
