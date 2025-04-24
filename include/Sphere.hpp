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

using Color = std::array<short, 3>;

namespace RayTracer
{
    class Sphere {
        public:
            Sphere(Math::Point3D const &center, double const &radius)
            : center(center), radius(radius), color({0, 0, 0}) {}
            Sphere(Math::Point3D const &center, double const &radius, const Color &col)
            : center(center), radius(radius), color(col) {}
            ~Sphere() = default;

            Color hits(Ray const &ray) const;

            Math::Point3D center;
            double radius;
            Color color;
    };
} // namespace RayTracer

#endif /* !Sphere_HPP_ */
