/*
** EPITECH PROJECT, 2025
** raytracer
** File description:
** Rectangle3D
*/

#ifndef RECTANGLE3D_HPP_
#define RECTANGLE3D_HPP_

#include "Point3D.hpp"

namespace rt
{
    class Rectangle3D {
        public:
            Rectangle3D(Point3D const &origin, Vector3D const &bottom_side, Vector3D const &left_side)
            : origin(origin), bottom_side(bottom_side), left_side(left_side) {}
            ~Rectangle3D() = default;

            Point3D pointAt(double u, double v);

            Point3D origin;
            Vector3D bottom_side;
            Vector3D left_side;
    };
} // namespace rt

#endif /* !RECTANGLE3D_HPP_ */
