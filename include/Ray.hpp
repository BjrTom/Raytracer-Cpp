/*
** EPITECH PROJECT, 2025
** raytracer
** File description:
** Ray
*/

#ifndef RAY_HPP_
#define RAY_HPP_

#include "Point3D.hpp"
#include "Vector3D.hpp"

namespace RayTracer
{
    class Ray {
        public:
            Ray() : origin(Math::Point3D()), direction(Math::Vector3D()) {}
            Ray(Math::Point3D const &point, Math::Vector3D const &vector)
            : origin(point), direction(vector) {}
            ~Ray() = default;

            // Math::Point3D at(double t);

            Math::Point3D origin;
            Math::Vector3D direction;
    };
} // namespace RayTracer


#endif /* !RAY_HPP_ */
