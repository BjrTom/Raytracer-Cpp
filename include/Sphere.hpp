/*
** EPITECH PROJECT, 2025
** raytracer
** File description:
** Shpere
*/

#ifndef SHPERE_HPP_
#define SHPERE_HPP_
#include "Ray.hpp"
#include <array>


namespace rt
{
    class Sphere {
        public:
            Sphere(rt::Point3D const &center, double const &radius)
            : center(center), radius(radius), color({0, 0, 0}) {}
            Sphere(rt::Point3D const &center, double const &radius, const Color &col)
            : center(center), radius(radius), color(col) {}
            ~Sphere() = default;

            Color hits(Ray const &ray) const;

            rt::Point3D center;
            double radius;
            Color color;
    };
} // namespace rt

#endif /* !Sphere_HPP_ */
