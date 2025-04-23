/*
** EPITECH PROJECT, 2025
** raytracer
** File description:
** Shpere
*/

#ifndef SHPERE_HPP_
#define SHPERE_HPP_
#include "Ray.hpp"

namespace RayTracer
{
    class Shpere {
        public:
            Shpere(Math::Point3D const &center, double const &radius)
            : center(center), radius(radius) {}
            ~Shpere() = default;

            bool hits(Ray const &ray) const;

            Math::Point3D center;
            double radius;
    };
} // namespace RayTracer

#endif /* !SHPERE_HPP_ */
