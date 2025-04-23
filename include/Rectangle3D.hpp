/*
** EPITECH PROJECT, 2025
** raytracer
** File description:
** Rectangle3D
*/

#ifndef RECTANGLE3D_HPP_
#define RECTANGLE3D_HPP_

#include "Point3D.hpp"

class Rectangle3D {
    public:
        Rectangle3D(Math::Point3D const &origin, Math::Vector3D const &bottom_side, Math::Vector3D const &left_side)
        : origin(origin), bottom_side(bottom_side), left_side(left_side) {}
        ~Rectangle3D() = default;

        Math::Point3D pointAt(double u, double v);

        Math::Point3D origin;
        Math::Vector3D bottom_side;
        Math::Vector3D left_side;
};

#endif /* !RECTANGLE3D_HPP_ */
