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

    Point Sphere3D::hits(const Ray3D &ray, int racine) const
    {
        Vector N = ray.origin - this->origin;

        double a = ray.direction.dot(ray.direction);
        double b = ray.direction.dot(N) * 2;
        double c = N.dot(N) - this->radius * this->radius;

        double delta = this->discriminant(a, b, c);
        double k = racine == 1 ? this->racinesPos(a, b, c) : this->racinesNeg(a, b, c);

        if (delta >= 0)
            return Point(ray.origin + (ray.direction * k));
        return Point(0, 0, 0);
    }

    __global__ double discriminant(const double &a, const double &b, const double &c) const
    { return std::pow(b, 2) - 4 * a * c; }

    __global__ double racinesPos(const double &a, const double &b, const double &c) const
    {
        double delta = discriminant(a, b, c);
        double x = (-b + std::sqrt(delta)) / (2 * a);

        return x;
    }

    __global__ double racinesNeg(const double &a, const double &b, const double &c) const
    {
        double delta = discriminant(a, b, c);
        double x = (-b - std::sqrt(delta)) / (2.0 * a);

        return x;
    }

    __global__ Point hits(const Sphere3D &s, const Ray3D &ray, int racine)
    {
        Vector N = ray.origin - s.origin;

        double a = ray.direction.dot(ray.direction);
        double b = ray.direction.dot(N) * 2;
        double c = N.dot(N) - s.radius * s.radius;

        double delta = discriminant(a, b, c);
        double k = racine == 1 ? racinesPos(a, b, c) : racinesNeg(a, b, c);

        if (delta >= 0)
            return Point(ray.origin + (ray.direction * k));
        return Point(0, 0, 0);
    }
}
