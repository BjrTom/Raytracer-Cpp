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

    double Sphere3D::racinesPos(const double &a, const double &b, const double &c) const
    {
        double delta = discriminant(a, b, c);
        double x = (-b + std::sqrt(delta)) / (2 * a);

        return x;
    }

    double Sphere3D::racinesNeg(const double &a, const double &b, const double &c) const
    {
        double delta = discriminant(a, b, c);
        double x = (-b - std::sqrt(delta)) / (2.0 * a);

        return x;
    }

    bool Sphere3D::hits(const Ray3D &ray, Point &hPoint, int racine) const
    {
        Vector N = this->origin - ray.origin;

        double a = ray.direction.dot(ray.direction);
        double b = ray.direction.dot(N) * -2;
        double c = N.dot(N) - (this->radius * this->radius);

        double delta = this->discriminant(a, b, c);
        double k = racine == 1 ? this->racinesPos(a, b, c) : this->racinesNeg(a, b, c);

        if (delta >= 0) {
            hPoint = (Point)(ray.origin + (ray.direction * k));
            return true;
        }
        return false;
    }
}
