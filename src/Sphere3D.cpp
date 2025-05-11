/*
** EPITECH PROJECT, 2025
** raytracer
** File description:
** Sphere
*/

#include "Sphere3D.hpp"
#include "Ray3D.hpp"
#include <cmath>

namespace rt
{
    bool Sphere3D::hits(const Ray3D &ray, Point &hPoint, int racine) const
    {
        const Vector N = this->origin - ray.getOrigin();

        const double a = ray.direction.dot(ray.direction);
        const double b = ray.direction.dot(N) * -2;
        const double c = N.dot(N) - std::pow(this->radius, 2);

        double delta = std::pow(b, 2) - 4 * a * c;
        if (delta >= 0) {
            const double k = (-b + (racine == 1 ? std::sqrt(delta) : -std::sqrt(delta))) / (2 * a);
            hPoint = (Point)(ray.getOrigin() + (ray.direction * k));
            return true;
        }
        return false;
    }
}
