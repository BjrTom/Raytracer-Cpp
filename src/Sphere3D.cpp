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
    double Sphere3D::discriminant(const double &a, const double &b, const double &c) const
    { return std::pow(b, 2) - 4 * a * c; }

    bool Sphere3D::hits(const Ray3D &ray, Point &hPoint, int racine) const
    {
        Vector N = this->origin - ray.getOrigin();

        double a = ray.direction.dot(ray.direction);
        double b = ray.direction.dot(N) * -2;
        double c = N.dot(N) - (this->radius * this->radius);

        double delta = this->discriminant(a, b, c);

        if (delta >= 0) {
            double k = (-b + (racine == 1 ? std::sqrt(delta) : -std::sqrt(delta))) / (2 * a);
            hPoint = (Point)(ray.getOrigin() + (ray.direction * k));
            return true;
        }
        return false;
    }
}
