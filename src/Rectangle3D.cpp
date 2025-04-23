/*
** EPITECH PROJECT, 2025
** raytracer
** File description:
** Rectangle3D
*/

#include "Rectangle3D.hpp"

Math::Point3D Rectangle3D::pointAt(double u, double v)
{
    if (u > 1 || u < 0 || v > 1 || v < 0)
        return {-1, -1, -1};
    return Math::Point3D((this->left_side * u + this->bottom_side * v)) - this->origin;
}
