/*
** EPITECH PROJECT, 2025
** raytracer
** File description:
** Rectangle3D
*/

#include "Rectangle3D.hpp"

namespace rt
{
    Point3D Rectangle3D::pointAt(double u, double v)
    {
        // if (u > 1 || u < 0 || v > 1 || v < 0)
        //     return {-1, -1, -1};
        return this->origin + rt::Vector3D(this->bottom_side * u + this->left_side * v);
    }
} // namespace rt
