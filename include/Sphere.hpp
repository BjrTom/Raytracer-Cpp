/*
** EPITECH PROJECT, 2025
** raytracer
** File description:
** Shpere
*/

#ifndef SHPERE_HPP_
#define SHPERE_HPP_

#include "Ray.hpp"

namespace rt
{
    class Sphere {
        public:
            Sphere(Point3D const &center, double const &radius)
            : center(center), radius(radius), color({0, 0, 0}) {}
            Sphere(Point3D const &center, double const &radius, const Color &col)
            : center(center), radius(radius), color(col) {}
            ~Sphere() = default;

            Point3D hits(Ray const &ray, int racine) const;

            Point3D center;
            double radius;
            Color color;
    };
} // namespace rt

#endif /* !Sphere_HPP_ */
