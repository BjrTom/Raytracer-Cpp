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

namespace rt
{
    class Ray {
        public:
            Ray() : origin(rt::Point3D()), direction(rt::Vector3D()) {}
            Ray(rt::Point3D const &ori, rt::Vector3D const &dir)
            : origin(ori), direction(dir) {}
            ~Ray() = default;

            // rt::Point3D at(double t);

            rt::Point3D origin;
            rt::Vector3D direction;
    };
} // namespace rt


#endif /* !RAY_HPP_ */
